module fred #(
    // This design does not yet fully support RV64, or higher. Note also XLEN > 64 is unratified.
    // ILEN != 32 (other than for C extension) is not riscv ISA compliant!
    // We leave these options here regardless, but think carefully before adjusting.
    localparam int XLEN = 32,
    localparam int ILEN = 32,
    parameter string ROM_FILE = "../tb/program.hex",
    parameter int ROM_SIZE = 2 ** 10,
    parameter string DATA_FILE = "../tb/data.hex",
    parameter int DATA_SIZE = 2 ** 20,
    localparam type XWORD = logic [XLEN-1:0],
    localparam type IWORD = logic [ILEN-1:0]
) (
    input  logic clk,
    input  logic rst,
    output XWORD a0
);

  import fred_types::*;

  pipeline_if pipeIf ();
  branch_if branchIf ();
  haz_if hazIf ();

  `define FRED_SV
  `include "types.svh"
  `undef FRED_SV

  if_stage IFStage (
      .clk (clk),
      .rst (rst),
      .en  (~hazIf.stall_if),
      .bra (branchIf),
      .pipe(pipeIf)
  );

  IWORD instr;
  XWORD rs1_val, rs2_val, res, dmem_res;

  i_mem #(
      .ROM_FILE(ROM_FILE),
      .ROM_SIZE(ROM_SIZE)
  ) iMem (
      .clk (clk),
      .en  (~hazIf.stall_id),
      .clr (hazIf.flush_id || rst),
      .addr(pipeIf.if_id_in.pc),
      .dout(instr)
  );

  pipe_reg #(
      .T(if_id_t),
      .CLR_VAL('0)
  ) if_id_reg (
      .clk (clk),
      .en  (~hazIf.stall_id),
      .clr (hazIf.flush_id || rst),
      .din (pipeIf.if_id_in),
      .dout(pipeIf.if_id_out)
  );

  id_stage IDStage (
      .haz  (hazIf),
      .bra  (branchIf),
      .pipe (pipeIf),
      .instr(instr)
  );

  reg_file regFile (
      .clk(clk),
      .ad1(pipeIf.id_ex_in.rs1),
      .ad2(pipeIf.id_ex_in.rs2),
      .ad3(pipeIf.mem_wb_out.rd),
      .we3(pipeIf.mem_wb_out.ctrl.reg_we),
      .wd3(res),
      .rd1(rs1_val),
      .rd2(rs2_val),
      .a0 (a0)
  );

  pipe_reg #(
      .T(id_ex_t),
      .CLR_VAL('0)
  ) id_ex_reg (
      .clk (clk),
      .en  (1'b1),
      .clr (hazIf.flush_ex || rst),
      .din (pipeIf.id_ex_in),
      .dout(pipeIf.id_ex_out)
  );

  ex_stage EXStage (
      .haz(hazIf),
      .bra(branchIf),
      .pipe(pipeIf),
      .rs1_val(rs1_val),
      .rs2_val(rs2_val)
  );

  pipe_reg #(
      .T(ex_mem_t),
      .CLR_VAL('0)
  ) ex_mem_reg (
      .clk (clk),
      .en  (1'b1),
      .clr (rst),
      .din (pipeIf.ex_mem_in),
      .dout(pipeIf.ex_mem_out)
  );

  mem_stage MEMStage (
      .haz (hazIf),
      .pipe(pipeIf)
  );

  d_mem #(
      .DATA_FILE(DATA_FILE),
      .DATA_SIZE(DATA_SIZE)
  ) dMem (
      .clk(clk),
      .rst(rst),
      .data_ctrl(pipeIf.ex_mem_out.ctrl.data),
      .din(pipeIf.ex_mem_out.rs2_val),
      .addr(pipeIf.ex_mem_out.res),
      .dout(dmem_res)
  );

  pipe_reg #(
      .T(mem_wb_t),
      .CLR_VAL('0)
  ) mem_wb_reg (
      .clk (clk),
      .en  (1'b1),
      .clr (rst),
      .din (pipeIf.mem_wb_in),
      .dout(pipeIf.mem_wb_out)
  );

  wb_stage WBStage (
      .haz(hazIf),
      .pipe(pipeIf),
      .dmem_res(dmem_res),
      .res(res)
  );

  assign hazIf.num_flush_cycles = branchIf.num_flush_cycles;
  hazard_unit hazardUnit (.haz(hazIf));

  jumpbox jumpboxInstance (.bra(branchIf));

endmodule
