package fred_types;

  // Enums

  typedef enum logic [3:0] {
    ALU_ADD,
    ALU_SUB,
    ALU_OR,
    ALU_XOR,
    ALU_AND,
    ALU_SLL,
    ALU_SRL,
    ALU_SRA,
    ALU_SLT,  // set out = 32'b1 if op1 < op2
    ALU_SLTU  // set out = 32'b1 if op1 < op2 (treat unsigned)
  } alu_op_e  /*verilator public*/;

  typedef struct packed {
    logic n, z, c, v;  // C, V are not strictly defined for non ADD/SUB operations
  } alu_flags_t  /*verilator public*/;

  typedef enum logic [1:0] {
    PC_NO_JUMP,   // pc <= pc + 4
    PC_JUMP_REL,  // pc <= pc + imm     [uses a separate adder]
    PC_JUMP_ABS   // pc <= (rs1 + imm)  [uses ALU]
  } pc_src_e  /*verilator public*/;

  typedef enum logic [2:0] {
    REG_SRC_ALU,   // rd3 <= alu.out
    REG_SRC_DMEM,  // rd3 <= dmem.out
    REG_SRC_PC,     // rd3 <= (pc + 4)
    REG_SRC_PC_IMM,  // rd3 <= (pc + imm)
    REG_SRC_IMM     // rd3 <= imm [used by LUI]
  } reg_src_e  /*verilator public*/;

  typedef enum logic [1:0] {  // these explicitly given values as logic relies on their order
    D_MEM_WORD = 2'b00,  // [31:0]
    D_MEM_HALF = 2'b01,  // [15:0]
    D_MEM_BYTE = 2'b10   // [7:0]
  } d_mem_rw_size_e  /*verilator public*/;

  typedef enum {
    FWD_NO,
    FWD_MEM,
    FWD_WB
  } fwd_e  /* verilator public */;

  typedef enum logic [1:0] {
    BRANCH_NONE,
    BRANCH_JAL,   // JAL
    BRANCH_JALR,  // JALR
    BRANCH_BR     // Any conditional branch
  } branch_e  /*verilator public*/;

  // Structs

  typedef struct packed {
    d_mem_rw_size_e size;
    logic we, sign_ext;
  } d_mem_t  /*verilator public*/;

endpackage  //fred_types
