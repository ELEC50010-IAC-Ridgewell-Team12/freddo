module alu #(
    parameter int XLEN = 32
) (
    alu_if.alu aluIf
);
  import fred_types::*;

  logic [XLEN-1:0] intermediate;  // For overflow reasons

  // Handle intermediate calculation
  always_comb begin
    unique case (aluIf.alu_op)
      ALU_ADD: intermediate = aluIf.op1 + aluIf.op2;
      ALU_AND: intermediate = aluIf.op1 & aluIf.op2;
      ALU_OR: intermediate = aluIf.op1 | aluIf.op2;
      ALU_SLL: intermediate = aluIf.op1 << aluIf.op2[4:0];  // Logical shift left
      ALU_SLT: intermediate = (aluIf.op1 < aluIf.op2) ? 1 : 0;  // 1->out if op1<op2 else 0
      ALU_SLTU:
      intermediate = (unsigned'(aluIf.op1) < unsigned'(aluIf.op2)) ? 1 : 0;  // 0-extend for U
      ALU_SRA: intermediate = signed'(aluIf.op1) >>> aluIf.op2[4:0];  // Arithmetic SR
      ALU_SRL: intermediate = aluIf.op1 >> aluIf.op2[4:0];  // Logical SR
      ALU_SUB: intermediate = aluIf.op1 - aluIf.op2;
      ALU_XOR: intermediate = aluIf.op1 ^ aluIf.op2;

      default: intermediate = 0;  // Default case
    endcase
  end

  // Handle aluIf.res
  assign aluIf.res = intermediate[XLEN-1:0], aluIf.eq = (aluIf.res == 0);

endmodule
