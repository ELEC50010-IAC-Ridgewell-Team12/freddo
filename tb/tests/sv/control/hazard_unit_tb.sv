/* verilator lint_off IMPORTSTAR */
import fred_types::*;
/* verilator lint_on IMPORTSTAR */

module hazard_unit_tb #(
    localparam type XWORD = logic [31:0],
    localparam type RADDR = logic [ 4:0]
) (
    input RADDR rs1_id,
    rs2_id,
    rs1_ex,
    rs2_ex,
    rd_ex,
    rd_mem,
    rd_wb,
    input reg_src_e reg_src_ex,
    input logic rd_mem_we,
    rd_wb_we,
    input logic [1:0] num_flush_cycles,
    output fwd_e fwd_rs1,
    fwd_rs2,
    output logic stall_if,
    stall_id,
    flush_id,
    flush_ex
);

  typedef struct packed {
    RADDR addr;
    logic we;
  } reg_t;


  haz_if haz ();

  hazard_unit hazardUnit (.*);

  logic _unused;
  assign _unused = 1'b0 && &{haz.res_mem, haz.res_wb},
      {haz.res_mem, haz.res_wb} = 0;  // not used by haz unit

  assign haz.rs1_id = rs1_id,
      haz.rs2_id = rs2_id,
      haz.rs1_ex = rs1_ex,
      haz.rs2_ex = rs2_ex,
      haz.rd_ex = rd_ex,
      haz.reg_src_ex = reg_src_ex,
      haz.rd_mem = '{
          we: rd_mem_we,
          addr: rd_mem
      },
      haz.rd_wb = '{
          we: rd_wb_we,
          addr: rd_wb
      },
      haz.num_flush_cycles = num_flush_cycles,
      fwd_rs1 = haz.fwd_rs1,
      fwd_rs2 = haz.fwd_rs2,
      stall_if = haz.stall_if,
      stall_id = haz.stall_id,
      flush_id = haz.flush_id,
      flush_ex = haz.flush_ex;

endmodule
