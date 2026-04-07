/* verilator lint_off IMPORTSTAR */
import fred_types::*;
/* verilator lint_on IMPORTSTAR */

module jumpbox_tb (
    input logic [31:0] pc_id,
    pc_ex,
    res_ex,
    pc_plus_four_ex,
    pc_plus_imm_ex,
    pc_plus_imm_id,

    input branch_e       branch_id,        // detect type (JAL/JALR/BR) in ID
    branch_ex,  // detect type in EX
    input logic          branch_taken_ex,  // Branch resolved as success in EX
    input logic    [1:0] in_fsm,

    output logic    [ 1:0] num_flush_cycles,   // Sent to hazard unit to flush for 1/2 cycles
    output logic           miss,               // Have missed? (rewrite pc_if)
    output logic    [31:0] branch_target,      // value to rewrite pc_if with
    output logic           we,
    branch_taken,
    output branch_e        branch_type,
    output logic    [31:0] branch_instr_addr,
    bpu_branch_target,
    output logic    [ 1:0] fsm
);

  branch_if branchIf ();

  // Input
  assign branchIf.pc_id = pc_id,
      branchIf.pc_ex = pc_ex,
      branchIf.res_ex = res_ex,
      branchIf.pc_plus_four_ex = pc_plus_four_ex,
      branchIf.pc_plus_imm_ex = pc_plus_imm_ex,
      branchIf.pc_plus_imm_id = pc_plus_imm_id,
      branchIf.branch_id = branch_id,
      branchIf.branch_ex = branch_ex,
      branchIf.branch_taken_ex = branch_taken_ex,
      branchIf.fsm = in_fsm;

  // Output
  assign num_flush_cycles = branchIf.num_flush_cycles,
      miss = branchIf.miss,
      branch_target = branchIf.branch_target,
      we = branchIf.bpu_write.we,
      branch_taken = branchIf.bpu_write.branch_taken,
      branch_type = branchIf.bpu_write.branch_type,
      branch_instr_addr = branchIf.bpu_write.branch_instr_addr,
      bpu_branch_target = branchIf.bpu_write.branch_target,
      fsm = branchIf.bpu_write.fsm;

  jumpbox jumpboxInstance (.bra(branchIf));

endmodule
