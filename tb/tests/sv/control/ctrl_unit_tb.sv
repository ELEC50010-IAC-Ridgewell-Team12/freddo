/* verilator lint_off IMPORTSTAR */
import fred_types::*;
/* verilator lint_on IMPORTSTAR */

module ctrl_unit_tb (
    input logic [31:0] instr,
    output ctrl_id_ex_t ctrl
);

  ctrl_unit ctrlUnit (.*);

endmodule
