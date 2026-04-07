import fred_types::alu_op_e;

module alu_tb (
    input logic [31:0] op1,
    op2,
    input alu_op_e opcode,
    output logic [31:0] result,
    output logic eq
);

  alu_if aluIf ();

  alu aluI (.*);

  assign aluIf.op1 = op1;
  assign aluIf.op2 = op2;
  assign aluIf.alu_op = opcode;

  assign eq = aluIf.eq;
  assign result = aluIf.res;

endmodule
