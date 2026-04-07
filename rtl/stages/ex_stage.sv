module ex_stage #(
    parameter  int  XLEN  = 32,
    localparam type XWORD = logic [XLEN-1:0]
) (
    haz_if.ex haz,
    branch_if.ex bra,
    pipeline_if.ex pipe,
    input XWORD rs1_val,
    rs2_val
);

  import fred_types::*;

  `include "types.svh"

  id_ex_t  in = pipe.id_ex_out;
  ex_mem_t out;
  assign pipe.ex_mem_in = out;

  XWORD rs2_val_fwd;

  alu_if #(XLEN) aluIf ();

  always_comb begin
    unique case (haz.fwd_rs1)
      FWD_NO:  aluIf.op1 = rs1_val;
      FWD_MEM: aluIf.op1 = haz.res_mem;
      FWD_WB:  aluIf.op1 = haz.res_wb;
    endcase
    unique case (haz.fwd_rs2)
      FWD_NO:  rs2_val_fwd = rs2_val;
      FWD_MEM: rs2_val_fwd = haz.res_mem;
      FWD_WB:  rs2_val_fwd = haz.res_wb;
    endcase
    aluIf.op2 = in.ctrl.alu_src ? in.imm : rs2_val_fwd;
  end

  assign aluIf.alu_op = in.ctrl.alu_op;

  alu aluInstance (.*);

  function automatic logic should_take_branch(branch_e branch, logic branch_eq, logic eq);
    return (branch == BRANCH_JALR || (branch == BRANCH_BR && branch_eq == eq));
  endfunction

  // pipeIf
  assign out = '{
          ctrl: '{reg_we: in.ctrl.reg_we, reg_src: in.ctrl.reg_src, data: in.ctrl.data},
          imm: in.imm,
          pc_plus_four: in.pc_plus_four,
          pc_plus_imm: in.pc_plus_imm,
          res: aluIf.res,
          rs2_val: rs2_val_fwd,
          rd: in.rd
      };

  // hazIf
  assign haz.rs1_ex = in.rs1,
      haz.rs2_ex = in.rs2,
      haz.rd_ex = in.rd,
      haz.reg_src_ex = in.ctrl.reg_src;

  // branchIf
  assign bra.branch_taken_ex = should_take_branch(in.ctrl.branch, in.ctrl.branch_eq, aluIf.eq);
  assign bra.branch_ex = in.ctrl.branch,
      bra.res_ex = aluIf.res,
      bra.pc_ex = in.pc,
      bra.pc_plus_four_ex = in.pc_plus_four,
      bra.pc_plus_imm_ex = in.pc_plus_imm,
      bra.fsm = in.fsm;

endmodule
