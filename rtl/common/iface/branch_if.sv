interface branch_if #(
    parameter  int  XLEN  = 32,
    localparam type XWORD = logic [XLEN-1:0]
);

  // Adapted from Alex's original jumpbox ports:
  // https://github.com/ELEC50010-IAC-Ridgewell-Team12/fred/blob/23beeca483ccbfa965ca431cee9b1b33506c76fd/rtl/control/jumpbox.sv

  // JALR/BR are resolved in EX stage
  // JAL is resolved 1 cycle earlier (ID stage)

  import fred_types::*;

  XWORD
      pc_id,  // detect pred miss (JALR/BR) and write BPU (JAL)
      pc_ex,  // write BPU (JALR/BR)
      res_ex,  // rs1 + imm (JALR target)
      pc_plus_four_ex,  // pc + 4 (BR fail / else target)
      pc_plus_imm_ex,  // pc + imm (BR succeed target)
      pc_plus_imm_id;  // pc + imm (JAL target)
  branch_e
      branch_id,  // detect type (JAL/JALR/BR) in ID
      branch_ex;  // detect type in EX
  logic       branch_taken_ex;  // Branch resolved as success in EX
  logic [1:0] num_flush_cycles;  // Sent to hazard unit to flush for 1/2 cycles
  logic [1:0] fsm;
  logic       miss;  // Have missed? (rewrite pc_if)
  XWORD       branch_target;  // value to rewrite pc_if with

  typedef bpu_c#(XLEN)::bpu_write_t bpu_write_t;
  bpu_write_t bpu_write;  // Used for writing PC on miss and updating BPU

  modport bra(
      input branch_taken_ex, fsm,
      res_ex, pc_id, pc_ex,
      pc_plus_four_ex, pc_plus_imm_ex, pc_plus_imm_id, branch_id, branch_ex,
      output num_flush_cycles, miss, branch_target, bpu_write
  );  // Used by jumpbox

  modport if_(input miss, branch_target, bpu_write);

  modport id(output branch_id, pc_id, pc_plus_imm_id);

  modport ex(
      output branch_ex, branch_taken_ex, res_ex, pc_ex, pc_plus_four_ex, pc_plus_imm_ex, fsm
  );

endinterface  //branch_if
