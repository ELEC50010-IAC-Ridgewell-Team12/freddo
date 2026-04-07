module if_stage #(
    parameter  int  XLEN  = 32,
    localparam type XWORD = logic [XLEN-1:0]
) (
    input logic clk,
    input logic rst,
    input logic en,
    branch_if.if_ bra,
    pipeline_if.if_ pipe
);
  import fred_types::*;

  `include "types.svh"
  //

  if_id_t out;
  assign pipe.if_id_in = out;

  XWORD pc_reg_four, pc_pred;
  logic pred_taken;

  assign out.pc_plus_four = out.pc + 4;

  bpu bpuInstance (
      .clk(clk),
      .rst(rst),
      .pc(out.pc),
      .pred_taken(pred_taken),
      .pred_npc(pc_pred),
      .write(bra.bpu_write),
      .fsm(out.fsm)
  );

  pc_reg pcReg (
      .clk (clk),
      .rst (rst),
      .en  (en),
      .next(out.pc_plus_four),
      .pc  (pc_reg_four)
  );

  XWORD pc_if;
  assign pc_if = pred_taken ? pc_pred : pc_reg_four;

  always_comb begin
    if (bra.miss) out.pc = bra.branch_target;
    else out.pc = pc_if;
  end

endmodule
