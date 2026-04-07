module wb_stage #(
    parameter  int  XLEN  = 32,
    localparam type XWORD = logic [XLEN-1:0]
) (
    haz_if.wb haz,
    pipeline_if.wb pipe,
    input XWORD dmem_res,
    output XWORD res
);

  import fred_types::*;

  `include "types.svh"
  //

  mem_wb_t in = pipe.mem_wb_out;

  always_comb begin
    unique case (in.ctrl.reg_src)
      REG_SRC_ALU: res = in.res;
      REG_SRC_DMEM: res = dmem_res;
      REG_SRC_PC: res = in.pc_plus_four;
      REG_SRC_PC_IMM: res = in.pc_plus_imm;
      REG_SRC_IMM: res = in.imm;
      default: res = '0;  //invalid
    endcase
  end

  // hazIf
  assign haz.rd_wb = {in.rd, in.ctrl.reg_we}, haz.res_wb = res;

endmodule
