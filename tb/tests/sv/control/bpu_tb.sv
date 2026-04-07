/* verilator lint_off IMPORTSTAR */
import fred_types::*;
/* verilator lint_on IMPORTSTAR */

module bpu_tb (
    // read
    input logic clk,
    input logic rst,
    input logic [31:0] pc,
    output logic pred_taken,
    output logic [31:0] pred_npc,
    output logic [1:0] fsm_out,
    // write
    input logic we,
    input logic branch_taken,
    input branch_e branch_type,
    input logic [1:0] fsm_in,
    input logic [31:0] branch_instr_addr,
    branch_target
);

  bpu_c #(32)::bpu_write_t write;

  assign write = '{
          we: we,
          branch_taken: branch_taken,
          branch_type: branch_type,
          fsm: fsm_in,
          branch_instr_addr: branch_instr_addr,
          branch_target: branch_target
      };

  bpu #(32) bpuInstance (
      .fsm(fsm_out),
      .*
  );

endmodule
