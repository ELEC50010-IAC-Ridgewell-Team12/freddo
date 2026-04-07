import ctrl_types::ctrl_id_ex_t;

module ctrl_unit #(
    parameter  int  XLEN  = 32,
    localparam type XWORD = logic [XLEN-1:0]
) (
    /* verilator lint_off UNUSEDSIGNAL */
    input XWORD instr,
    /* verilator lint_on UNUSEDSIGNAL */
    output ctrl_id_ex_t ctrl
);

  import isa_types::*;
  import fred_types::*;

  logic [2:0] _f3;
  logic [6:0] _f7;
  assign {_f7, _f3} = {instr[31:25], instr[14:12]};
  opc_e _opc;
  assign _opc = opc_e'(instr[6:0]);

  /* verilator lint_off UNUSEDSIGNAL */
  function automatic alu_op_e get_alu_op(opc_e opc, logic [2:0] f3, logic [6:0] f7);
    /* verilator lint_on UNUSEDSIGNAL */
    unique case (opc)
      OPC_BRANCH:
      unique case (f3)
        F3_BEQ, F3_BNE: return ALU_SUB;
        F3_BLT, F3_BGE: return ALU_SLT;
        F3_BLTU, F3_BGEU: return ALU_SLTU;
        default: return ALU_SUB;  // Invalid branch instruction
      endcase

      OPC_LOAD, OPC_STORE,  // dmem.addr = rs1 + imm
      OPC_JALR:  // pc = rs1 + imm
      return ALU_ADD;

      OPC_OP_IMM: begin
        alu_op_e op;
        unique case (f3)
          F3_ADDI: op = ALU_ADD;
          F3_SLTI: op = ALU_SLT;
          F3_SLTIU: op = ALU_SLTU;
          F3_XORI: op = ALU_XOR;
          F3_ORI: op = ALU_OR;
          F3_ANDI: op = ALU_AND;
          F3_SLLI: op = ALU_SLL;
          F3_SRLI_SRAI: op = f7[5] ? ALU_SRA : ALU_SRL;
        endcase
        return op;
      end

      OPC_OP: begin
        alu_op_e op;
        unique case (f3)
          F3_ADD_SUB: op = f7[5] ? ALU_SUB : ALU_ADD;
          F3_SLL: op = ALU_SLL;
          F3_SLT: op = ALU_SLT;
          F3_SLTU: op = ALU_SLTU;
          F3_XOR: op = ALU_XOR;
          F3_SRL_SRA: op = f7[5] ? ALU_SRA : ALU_SRL;
          F3_OR: op = ALU_OR;
          F3_AND: op = ALU_AND;
        endcase
        return op;
      end

      OPC_AUIPC, OPC_LUI, OPC_JAL, OPC_MISC_MEM: return ALU_ADD;  // Do not use ALU
      default: return ALU_ADD;
    endcase
  endfunction

  function automatic logic get_alu_src(opc_e opc);
    unique case (opc)
      OPC_LOAD, OPC_STORE, OPC_OP_IMM, OPC_JALR: return 1'b1;  // rs1, imm
      OPC_OP, OPC_BRANCH:                        return 1'b0;  // rs1, rs2
      OPC_AUIPC, OPC_LUI, OPC_JAL, OPC_MISC_MEM: return 1'b0;  // Do not use ALU
      default:                                   return 1'b0;
    endcase
  endfunction

  function automatic branch_e get_branch(opc_e opc);
    unique case (opc)
      OPC_JAL: return BRANCH_JAL;
      OPC_JALR: return BRANCH_JALR;
      OPC_BRANCH: return BRANCH_BR;
      default: return BRANCH_NONE;
    endcase
  endfunction

  function automatic logic get_branch_eq(opc_e opc, logic [2:0] f3);
    unique case (opc)
      OPC_BRANCH: begin
        unique case (f3)
          F3_BEQ, F3_BGE, F3_BGEU: return 1;
          F3_BNE, F3_BLT, F3_BLTU: return 0;
          default: return 0;  // Invalid branch instruction
        endcase
      end

      // Jumps
      OPC_JAL:  return 0;
      OPC_JALR: return 0;

      // Regular instructions don't use branch_eq
      default: return 0;
    endcase
  endfunction

  function automatic reg_src_e get_reg_src(opc_e opc);
    unique case (opc)
      OPC_LOAD: return REG_SRC_DMEM;
      OPC_OP_IMM, OPC_OP: return REG_SRC_ALU;
      OPC_LUI: return REG_SRC_IMM;
      OPC_JAL, OPC_JALR: return REG_SRC_PC;
      OPC_AUIPC: return REG_SRC_PC_IMM;
      OPC_STORE, OPC_BRANCH, OPC_MISC_MEM: return REG_SRC_ALU;  // doesn't write to regfile
      default: return REG_SRC_ALU;
    endcase
  endfunction

  function automatic logic get_reg_we(opc_e opc);
    unique case (opc)
      OPC_LOAD, OPC_OP_IMM, OPC_AUIPC, OPC_OP, OPC_LUI, OPC_JAL, OPC_JALR: return 1'b1;
      OPC_STORE, OPC_BRANCH, OPC_MISC_MEM: return 1'b0;
      default: return 1'b0;
    endcase
  endfunction

  function automatic d_mem_t get_data(opc_e opc, logic [2:0] f3);
    unique case (opc)
      OPC_LOAD: begin
        d_mem_rw_size_e size;
        logic sign_ext = 1'b1;
        case (f3)
          F3_LB:   size = D_MEM_BYTE;
          F3_LH:   size = D_MEM_HALF;
          F3_LW:   size = D_MEM_WORD;
          F3_LBU: begin
            size = D_MEM_BYTE;
            sign_ext = 1'b0;
          end
          F3_LHU: begin
            size = D_MEM_HALF;
            sign_ext = 1'b0;
          end
          default: size = D_MEM_WORD;  // Not a valid load instruction
        endcase
        return '{we: 1'b0, size: size, sign_ext: sign_ext};
      end

      OPC_STORE: begin
        d_mem_rw_size_e size;
        case (f3)
          F3_SB:   size = D_MEM_BYTE;
          F3_SH:   size = D_MEM_HALF;
          F3_SW:   size = D_MEM_WORD;
          default: size = D_MEM_WORD;  // Not a valid load instruction
        endcase
        return '{we: 1'b1, size: size, sign_ext: 1'b0};
      end

      default: return '{we: 1'b0, size: D_MEM_WORD, sign_ext: 1'b0};  // not load or store
    endcase
  endfunction

  assign ctrl = '{
          alu_op: get_alu_op(_opc, _f3, _f7),
          alu_src: get_alu_src(_opc),
          reg_we: get_reg_we(_opc),
          branch_eq: get_branch_eq(_opc, _f3),
          branch: get_branch(_opc),
          reg_src: get_reg_src(_opc),
          data: get_data(_opc, _f3)
      };

endmodule
