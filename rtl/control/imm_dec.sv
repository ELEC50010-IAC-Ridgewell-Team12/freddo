module imm_dec #(
    parameter int XLEN = 32
) (
    input  logic [XLEN-1:0] instr,
    output logic [XLEN-1:0] imm
);
  import isa_types::*;

  // imm_dec extended from lab4:
  // https://github.com/ELEC50010-IAC-Ridgewell-Team12/freya/blob/main/rtl/control_path/imm_dec.sv
  logic [6:0] opc;
  assign opc = instr[6:0];

  always_comb begin

    unique case (opc)
      // rv32i
      OPC_LOAD, OPC_OP_IMM, OPC_JALR: imm = {{20{instr[31]}}, instr[31:20]};  // I-type
      OPC_OP: imm = {XLEN{1'b0}};  // R-type
      OPC_AUIPC, OPC_LUI: imm = {instr[31:12], 12'b0};  // U-type
      OPC_STORE: imm = {{20{instr[31]}}, instr[31:25], instr[11:7]};  // S-type
      OPC_BRANCH: imm = {{20{instr[31]}}, instr[7], instr[30:25], instr[11:8], 1'b0};  // B-type
      OPC_JAL: imm = {{12{instr[31]}}, instr[19:12], instr[20], instr[30:21], 1'b0};  // J-type
      default: imm = {XLEN{1'b0}};
    endcase

  end

endmodule
