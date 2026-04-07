module mem_stage #(
    parameter int XLEN = 32
) (
    haz_if.mem haz,
    pipeline_if.mem pipe
);

  import fred_types::*;

  `include "types.svh"

  ex_mem_t in = pipe.ex_mem_out;
  mem_wb_t out;
  assign pipe.mem_wb_in = out;

  // pipeIf
  assign out = '{
          ctrl: '{reg_we: in.ctrl.reg_we, reg_src: in.ctrl.reg_src},
          imm: in.imm,
          pc_plus_four: in.pc_plus_four,
          pc_plus_imm: in.pc_plus_imm,
          res: in.res,
          rd: in.rd
      };

  // hazIf
  assign haz.rd_mem = {in.rd, in.ctrl.reg_we};
  always_comb begin
    unique case (in.ctrl.reg_src)
      REG_SRC_ALU: haz.res_mem = in.res;
      REG_SRC_PC: haz.res_mem = in.pc_plus_four;
      REG_SRC_PC_IMM: haz.res_mem = in.pc_plus_imm;
      REG_SRC_IMM: haz.res_mem = in.imm;
      REG_SRC_DMEM: haz.res_mem = '0;  // Not possible, must stall
      default: haz.res_mem = '0;
    endcase
  end

  // rs2_val isn't used here, but passed directly to d_mem
  wire _unused = 1'b0 && &{in.rs2_val};

endmodule
