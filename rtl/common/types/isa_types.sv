package isa_types;

  typedef enum logic [6:0] {
    // rv32i (to be implemented)
    OPC_LOAD     = 7'b00_000_11,
    OPC_OP_IMM   = 7'b00_100_11,
    OPC_AUIPC    = 7'b00_101_11,
    OPC_STORE    = 7'b01_000_11,
    OPC_OP       = 7'b01_100_11,
    OPC_LUI      = 7'b01_101_11,
    OPC_BRANCH   = 7'b11_000_11,
    OPC_JALR     = 7'b11_001_11,
    OPC_JAL      = 7'b11_011_11,
    // also rv32i, but not initially to be considered.
    // will need to be implemented for zi*
    OPC_MISC_MEM = 7'b00_011_11,  // rv32i: FENCE, FENCE.TSO      zifence: FENCE.I
    OPC_SYSTEM   = 7'b11_100_11,  // rv32i: PAUSE, ECALL, EBREAK  zicsr: CSR*
    // rv32a extension
    OPC_AMO      = 7'b01_011_11
  } opc_e  /*verilator public*/;

  typedef enum logic [2:0] {
    F3_ADDI      = 3'b000,
    F3_SLTI      = 3'b010,
    F3_SLTIU     = 3'b011,
    F3_XORI      = 3'b100,
    F3_ORI       = 3'b110,
    F3_ANDI      = 3'b111,
    F3_SLLI      = 3'b001,
    F3_SRLI_SRAI = 3'b101
  } f3_op_imm_e  /*verilator public*/;

  typedef enum logic [2:0] {
    F3_ADD_SUB = 3'b000,
    F3_SLL     = 3'b001,
    F3_SLT     = 3'b010,
    F3_SLTU    = 3'b011,
    F3_XOR     = 3'b100,
    F3_SRL_SRA = 3'b101,
    F3_OR      = 3'b110,
    F3_AND     = 3'b111
  } f3_op_e  /*verilator public*/;

  typedef enum logic [2:0] {
    F3_BEQ  = 3'b000,
    F3_BNE  = 3'b001,
    F3_BLT  = 3'b100,
    F3_BGE  = 3'b101,
    F3_BLTU = 3'b110,
    F3_BGEU = 3'b111
  } f3_branch_e  /*verilator public*/;

  typedef enum logic [2:0] {
    F3_LB  = 3'b000,
    F3_LH  = 3'b001,
    F3_LW  = 3'b010,
    F3_LBU = 3'b100,
    F3_LHU = 3'b101
  } f3_load_e  /*verilator public*/;

  typedef enum logic [2:0] {
    F3_SB = 3'b000,
    F3_SH = 3'b001,
    F3_SW = 3'b010
  } f3_store_e  /*verilator public*/;

endpackage  //isa_types
