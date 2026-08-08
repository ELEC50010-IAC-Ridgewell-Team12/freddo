module bpu_table #(
    parameter int HIST_LENGTH = 2,  // <= XLEN
    parameter int TABLE_ADDR_SIZE = 4
) (
    input XWORD pc,
    input logic [HIST_LENGTH-1:0] h,
    // TODO: Add ports for updating predictor per paper
    output logic pred_taken,
    output XWORD pred_npc,
    output logic hash_matches_tag
);
  import fred_types::*;

  // Tag matching
  assign hash_matches_tag = (pc_reg == table_entry.pc);

  // Tables for a TAGE branch predictor
  // See: André Seznec, Pierre Michaud. A case for (partially) tagged geometric history length branch prediction. The
  //      Journal of Instruction-Level Parallelism, 2006, 8, pp.23. ⟨hal-03408381⟩

  function automatic logic [TABLE_ADDR_SIZE-1:0] hash(XWORD pc, logic [HIST_LENGTH-1:0] h);
    // Avoid hash collisions; XOR is a cheap way of hashing
    return pc ^ h;
  endfunction

  localparam bpu_c#(XLEN)::bht_entry_t EMPTY_HT_ENTRY = '{
      pc: {XLEN{1'b0}},
      fsm: 2'b10,
      branch_opc: BRANCH_NONE,
      addr: {XLEN{1'b0}}
  };

  bpu_c #(XLEN)::bht_entry_t table[2 ** TABLE_ADDR_SIZE];

  initial begin
    table = '{default: EMPTY_HT_ENTRY};
  end

  logic [TABLE_ADDR_SIZE-1:0] tag;
  assign tag = hash(pc, h);

  XWORD pc_reg;
  logic h_reg;

  assign tag_reg = hash(pc_reg, h_reg);

  // Handle updating
  // TODO

  // Handle reading
  bpu_c #(XLEN)::bht_entry_t table_entry;
  always_comb begin
    if (hash_matches_tag) begin
      pred_npc = table_entry.addr;

      unique case (table_entry.branch_opc)
        BRANCH_BR: pred_taken = table_entry.pred;
        BRANCH_JAL, BRANCH_JALR: pred_taken = 1'b1;
        BRANCH_NONE: pred_taken = 1'b0;
      endcase

    end else begin
      // No known information about this branch
      // We don't know the immediate, so predict not taken
      pred_npc   = '0;
      pred_taken = 1'b0;
    end
  end
endmodule
