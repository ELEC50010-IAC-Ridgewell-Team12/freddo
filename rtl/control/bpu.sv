module bpu #(
    parameter  int  XLEN  = 32,
    localparam type XWORD = logic [XLEN-1:0],
    parameter  int  HLEN  = 5
) (
    input logic clk,
    input logic rst,
    output logic [1:0] fsm,
    // read
    input XWORD pc,
    output logic pred_taken,
    output XWORD pred_npc,
    // write
    input bpu_c#(XLEN)::bpu_write_t write
);
  import fred_types::*;

  typedef struct packed {
    logic [XLEN-1:0] pc;
    logic [1:0] fsm;
    branch_e branch_opc;
    logic [XLEN-1:0] addr;
  } bht_entry_t;  // PC, FSM, OPC, ADDR

  localparam bht_entry_t EMPTY_HT_ENTRY = '{
      pc: {XLEN{1'b0}},
      fsm: 2'b10,
      branch_opc: BRANCH_NONE,
      addr: {XLEN{1'b0}}
  };

  /* verilator lint_off UNUSEDSIGNAL */
  function automatic logic [HLEN-1:0] hash(XWORD addr);
    /* verilator lint_on UNUSEDSIGNAL */
    return addr[2+:HLEN];
    // Rationale for the above:
    // It is likely that the BHT will be filled with instructions that are near each other
    // To minimise misses, we should ensure that hash collisions are minimised within a small
    // range of addresses, hence use only the last few bits
  endfunction  // hash

  function automatic logic [1:0] iterate_fsm(logic [1:0] prev_state, logic taken);
    // All jumps will iterate the FSM, including JAL(R) and confused self-modifying code
    unique case (prev_state)
      2'h0: return ((taken) ? 2'h1 : 2'h0);
      2'h1: return ((taken) ? 2'h2 : 2'h0);
      2'h2: return ((taken) ? 2'h3 : 2'h1);
      2'h3: return ((taken) ? 2'h3 : 2'h2);
    endcase
  endfunction  // iterate_fsm

  // This contains a table that we index using PC
  // Table structure is in a spreadsheet in docs

  bht_entry_t branch_hash_table[2 ** HLEN];

  initial begin
    branch_hash_table = '{default: EMPTY_HT_ENTRY};
  end

  // Handle writing
  always_ff @(posedge clk) begin
    if (rst) begin
      // Set everything to 0
      branch_hash_table <= '{default: EMPTY_HT_ENTRY};
    end
    if (write.we) begin
      // Update the hash table
      branch_hash_table[hash(
          write.branch_instr_addr
      )] <=
      '{
          pc: write.branch_instr_addr,
          fsm: iterate_fsm(write.fsm, write.branch_taken),
          branch_opc: write.branch_type,
          addr: write.branch_target
      };
    end
  end

  XWORD pc_reg;

  // Handle reading and predicting
  bht_entry_t bht_entry;
  always_ff @(posedge clk) begin
    bht_entry <= branch_hash_table[hash(pc)];
    pc_reg <= pc;
  end

  always_comb begin
    if (pc_reg == bht_entry.pc) begin
      pred_npc = bht_entry.addr;

      unique case (bht_entry.branch_opc)
        BRANCH_BR: pred_taken = (bht_entry.fsm >= 2'h2);
        BRANCH_JAL, BRANCH_JALR: pred_taken = 1'b1;
        BRANCH_NONE: pred_taken = 1'b0;  // Miss is don't care
      endcase
    end else begin
      // No known information about this branch
      // We don't know the immediate, so predict not taken
      pred_npc   = '0;
      pred_taken = 1'b0;
    end
  end

  // It's possible for self-modifying code to place BRANCH_NONE in the table
  // BRANCH_NONE never takes, JAL(R) always takes regardless of FSM

  assign fsm = bht_entry.fsm;

endmodule
