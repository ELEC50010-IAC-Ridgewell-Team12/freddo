// PC taken from lab4
// https://github.com/ELEC50010-IAC-Ridgewell-Team12/freya/blob/main/rtl/pc/pc_reg.sv
module pc_reg #(
    parameter int XLEN = 32
) (
    input  logic            clk,
    input  logic            rst,
    input  logic            en,
    input  logic [XLEN-1:0] next,
    output logic [XLEN-1:0] pc
);

  always_ff @(posedge clk) begin
    if (rst) pc <= '0;
    else if (en) pc <= next;
  end

endmodule
