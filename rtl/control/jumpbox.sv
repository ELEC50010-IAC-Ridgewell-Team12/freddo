module jumpbox #(
    parameter  int  XLEN  = 32,
    localparam type XWORD = logic [XLEN-1:0]
) (
    branch_if.bra bra
);
  import fred_types::*;

  typedef enum logic [1:0] {
    HIT_JAL        = 2'b01,  // Prediction hit for EX, decode contains JAL
    HIT_NOT_JAL    = 2'b00,  // Prediction hit for EX, decode does not contain JAL
    MISS_TAKEN     = 2'b11,  // Prediction miss in EX, EX branch is taken
    MISS_NOT_TAKEN = 2'b10   // Prediction miss in EX, EX branch is not taken
  } flowchart_endstate_e;

  // EX resolution states ID miss
  logic is_miss_id;
  always_comb begin
    if (bra.pc_plus_four_ex == bra.pc_ex) is_miss_id = 0;  // EX is flushed
    else begin
      case (bra.branch_ex)
        BRANCH_BR:
        is_miss_id = (bra.pc_id !=
        (bra.branch_taken_ex ? bra.pc_plus_imm_ex : bra.pc_plus_four_ex));
        BRANCH_JALR: is_miss_id = (bra.pc_id != bra.res_ex);
        BRANCH_NONE: is_miss_id = (bra.pc_id != bra.pc_plus_four_ex);
        // BRANCH_JAL: JALs are resolved in ID so are always good in EX
        default: is_miss_id = 0;
      endcase
    end
  end

  // Get appropriate end state
  flowchart_endstate_e endstate;
  always_comb begin
    unique casez ({
      is_miss_id, (bra.branch_id == BRANCH_JAL), (bra.branch_taken_ex)
    })
      3'b01?: endstate = HIT_JAL;
      3'b00?: endstate = HIT_NOT_JAL;
      3'b1?1: endstate = MISS_TAKEN;
      3'b1?0: endstate = MISS_NOT_TAKEN;
    endcase
  end

  // Get BPU write enable
  always_comb begin
    if (bra.pc_plus_four_ex != bra.pc_ex) begin
      // No flush in EX
      bra.bpu_write.we = (bra.pc_id != bra.pc_plus_four_ex || bra.branch_ex != BRANCH_NONE);
    end else begin
      bra.bpu_write.we = '0;
    end
  end

  // Get number of flush cycles
  assign bra.num_flush_cycles = is_miss_id ? 1 : 0;

  // Get address of branching instruction that was run and branch type of branching instruction
  always_comb begin
    bra.bpu_write.branch_instr_addr = bra.pc_ex;
    bra.bpu_write.branch_type = bra.branch_ex;
  end

  // Get BPU target to write
  always_comb begin
    unique case (bra.branch_ex)
      BRANCH_NONE: bra.bpu_write.branch_target = bra.pc_plus_four_ex;
      BRANCH_JAL: bra.bpu_write.branch_target = bra.pc_plus_imm_ex;
      BRANCH_JALR: bra.bpu_write.branch_target = bra.res_ex;
      BRANCH_BR:
      bra.bpu_write.branch_target = (bra.branch_taken_ex) ?
      bra.pc_plus_imm_ex : bra.pc_plus_four_ex;
    endcase
  end

  assign bra.branch_target = (endstate == HIT_JAL) ? bra.pc_plus_imm_id :
    bra.bpu_write.branch_target;

  // Set miss for PC
  assign bra.miss = (is_miss_id || endstate == HIT_JAL);

  // Get branch_taken
  assign bra.bpu_write.branch_taken = bra.branch_taken_ex;

  // Deal with FSM
  assign bra.bpu_write.fsm = bra.fsm;

endmodule
