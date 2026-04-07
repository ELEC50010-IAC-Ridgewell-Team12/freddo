// ram with synchronous read and write

import fred_types::d_mem_t;

module d_mem #(
    parameter int XLEN = 32,
    parameter string DATA_FILE = "../tb/data.hex",
    parameter int DATA_SIZE = 2 ** 10,  // limit d_mem size to allow the model to simulate
    localparam type XWORD = logic [XLEN-1:0],
    localparam int DATA_WORDS = (DATA_SIZE + 3) / 4
) (
    input  logic   clk,
    input  logic   rst,
    input  d_mem_t data_ctrl,
    input  XWORD   addr,
    input  XWORD   din,
    output XWORD   dout
);

  import fred_types::*;

  // ECP5 LUTRAM is up to 64b, any more will not synthesise nicely.
  // However, we do not expect to support XLEN > 64 yet
  XWORD data[DATA_WORDS];

  initial begin
    $display("d_mem: attempting to load %0d bytes from %s...", DATA_SIZE, DATA_FILE);
    $readmemh(DATA_FILE, data);
  end

  int word_addr, byte_offset;
  logic misaligned;

  always_comb begin
    word_addr   = addr / (XLEN / 8);
    byte_offset = addr % (XLEN / 8);

    case (data_ctrl.size)
      D_MEM_BYTE: misaligned = 0;  // byte will never be misaligned
      D_MEM_HALF: misaligned = (byte_offset == (XLEN / 8) - 1);  // does not cross word boundary
      D_MEM_WORD: misaligned = (byte_offset != 0);  // word aligned (will need changing for rv64)
      default: misaligned = 1;  // invalid size
    endcase
  end

  // return 8'b0 for untracked addresses
  function automatic XWORD get_data(XWORD w);
    return (w < DATA_WORDS) ? data[w] : '0;
  endfunction

  // write
  always_ff @(posedge clk) begin
    // reset
    if (rst) $readmemh(DATA_FILE, data);

    else if (data_ctrl.we && !misaligned) begin

      // this is ugly, but neccessary for yosys to recognise the byte enables
      unique case (data_ctrl.size)
        D_MEM_BYTE: begin
          unique case (byte_offset)
            0: data[word_addr][7:0] <= din[7:0];
            1: data[word_addr][15:8] <= din[7:0];
            2: data[word_addr][23:16] <= din[7:0];
            3: data[word_addr][31:24] <= din[7:0];
            default: ;
          endcase
        end
        D_MEM_HALF: begin
          unique case (byte_offset)
            0: data[word_addr][15:0] <= din[15:0];
            1: data[word_addr][23:8] <= din[15:0];
            2: data[word_addr][31:16] <= din[15:0];
            default: ;
          endcase
        end
        D_MEM_WORD: data[word_addr] <= din;
        default: ;  // invalid data size
      endcase
    end
  end

  XWORD draw;
  always_comb draw = get_data(word_addr);

  always_ff @(posedge clk) begin
    case (data_ctrl.size)
      D_MEM_BYTE:
      dout <= data_ctrl.sign_ext ?
        XLEN'(signed'(draw[byte_offset*8+:8])) :
        XLEN'(draw[byte_offset*8+:8]);
      D_MEM_HALF:
      dout <= data_ctrl.sign_ext ?
        XLEN'(signed'(draw[byte_offset*8+:16])) :
        XLEN'(draw[byte_offset*8+:16]);
      D_MEM_WORD: dout <= data_ctrl.sign_ext ? signed'(draw) : draw;
      default: dout <= '0;
    endcase
  end

endmodule
