// Most of this is based on or taken from our implementation of Lab 4 (Freya)
// See https://github.com/ELEC50010-IAC-Ridgewell-Team12/freya/blob/main/rtl/alu/reg_file.sv
// as of commit 40d9dcd
// Original authors: Alex Hegedus-Adkin, Thomas Aldrian, George Robertson

module reg_file #(
    parameter int XLEN = 32,
    parameter int REG_ADDR_WIDTH = 5,
    localparam int REG_COUNT = 2 ** REG_ADDR_WIDTH
) (
    input logic clk,
    input logic [REG_ADDR_WIDTH-1:0] ad1,
    ad2,
    ad3,
    input logic we3,
    input logic [XLEN-1:0] wd3,
    output logic [XLEN-1:0] rd1,
    rd2,
    a0
);

  logic [XLEN-1:0] registers[REG_COUNT-1:1];

  // Initialise regfile to zeroes
  initial begin
    registers = '{default: 'b0};
  end

  // Handle writing to ad3
  always_ff @(posedge clk) begin
    if (we3 == 1 && ad3 != 0) registers[ad3] <= wd3;
  end

  // Handle rd1, rd2. write-first
  always_ff @(posedge clk) begin
    if (ad1 != 0) rd1 <= (ad1 == ad3) ? wd3 : registers[ad1];
    else rd1 <= 32'b0;  // Handle x0 for read port 1

    if (ad2 != 0) rd2 <= (ad2 == ad3) ? wd3 : registers[ad2];
    else rd2 <= 32'b0;  // Handle x0 for read port 2

    a0 <= registers[10];
  end

endmodule
