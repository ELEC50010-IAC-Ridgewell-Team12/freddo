import fred_types::d_mem_rw_size_e;
import fred_types::d_mem_t;

module d_mem_tb (
    input logic clk,
    input d_mem_rw_size_e size,
    input logic we,
    sign_ext,
    rst,
    input logic [31:0] addr,
    input logic [31:0] din,
    output logic [31:0] dout
);
  d_mem_t data_ctrl;
  assign data_ctrl = '{we: we, sign_ext: sign_ext, size: size};

  d_mem memInstance (.*);
endmodule
