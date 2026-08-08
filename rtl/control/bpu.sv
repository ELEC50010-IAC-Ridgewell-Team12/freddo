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

  // Instantiates predictors per the table in the TAGE paper

  // Updates predictors per the table in the TAGE paper

endmodule
