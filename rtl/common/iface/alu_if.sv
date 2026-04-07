interface alu_if #(
    parameter  int  XLEN   = 32,
    localparam type XWORDS = logic signed [XLEN-1:0]
);

  import fred_types::*;

  XWORDS op1, op2, res;
  alu_op_e alu_op;
  logic eq;

  modport alu(input op1, op2, alu_op, output res, eq);

endinterface  //alu_if
