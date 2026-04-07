module pipe_reg #(
    parameter type T = logic,
    parameter T CLR_VAL = '0
) (
    input logic clk,
    input logic en,
    input logic clr,
    input T din,
    output T dout
);

  always_ff @(posedge clk) begin
    if (clr) dout <= CLR_VAL;
    else if (en) dout <= din;
  end

endmodule
