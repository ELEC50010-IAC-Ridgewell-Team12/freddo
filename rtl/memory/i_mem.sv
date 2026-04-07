// little endian ROM (least significant byte stored at the lowest memory address)
// synchronous read
// parts taken from lab4:
// https://github.com/ELEC50010-IAC-Ridgewell-Team12/freya/blob/main/rtl/control_path/instr_mem.sv

module i_mem #(
    parameter int XLEN = 32,
    parameter int ILEN = 32,
    parameter int ROM_SIZE = 2 ** 10,  // 1 KB instruction memory
    parameter string ROM_FILE = "../tb/program.hex",
    localparam type XWORD = logic [XLEN-1:0],
    localparam type IWORD = logic [ILEN-1:0],
    localparam int ROM_WORDS = (ROM_SIZE + 3) / 4
) (
    input  logic clk,
    input  logic en,
    input  logic clr,
    input  XWORD addr,
    output IWORD dout
);

  // ECP5 LUTRAM is up to 64b, any more will not synthesise nicely.
  // However, we do not expect to support ILEN > 32
  IWORD rom[ROM_WORDS];

  logic misaligned;

  // Will need to be updated for c extension or ILEN != 32
  always_comb begin
    misaligned = |addr[1:0];  // Not on word boundary.
  end

  initial begin
    $display("i_mem: attempting to load %0d bytes from %s...", ROM_SIZE, ROM_FILE);
    $readmemh(ROM_FILE, rom);
  end

  function automatic IWORD get_data(XWORD a);
    int w = a / (ILEN / 8);  // word index
    if (w < ROM_WORDS) return rom[w];
    else return '0;
  endfunction

  always_ff @(posedge clk) begin
    if (misaligned || clr) dout <= '0;  // illegal read
    else if (en) dout <= get_data(addr);
  end

endmodule
