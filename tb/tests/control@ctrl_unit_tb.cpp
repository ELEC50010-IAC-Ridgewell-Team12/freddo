/**
 * Verifies behaviour of control unit, exits with 0 on success.
 */

#include "Vdut_fred_types.h"
#include "standard_testbench.h"

Vdut* top;
VerilatedVcdC* tfp;

typedef enum { rs2, imm } ALUSrc;

#define RUN(_instr, _ctrl) \
    top->instr = _instr;   \
    top->eval();           \
    _ctrl.set(top->ctrl);

class CtrlUnitTestbench : public StandardTestbench {
   protected:
    void initialiseInputs() override { top->instr = 0; }
};

#pragma region RV32I Base Instruction Set

TEST_F(CtrlUnitTestbench, CtrlUnit0_LoadUpperImm) {
    Vdut_ctrl_id_ex_t__struct__0 ctrl;
    const int instr = 0x1e240337;  // lui t1, 123456
    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.branch, Vdut_fred_types::BRANCH_NONE);
    EXPECT_EQ(ctrl.reg_src, Vdut_fred_types::REG_SRC_IMM);
}

TEST_F(CtrlUnitTestbench, CtrlUnit1_AddUpperImmToPC) {
    Vdut_ctrl_id_ex_t__struct__0 ctrl;
    const int instr = 0x0ffff317;  // auipc t1, 0xffff
    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.branch, Vdut_fred_types::BRANCH_NONE);
    EXPECT_EQ(ctrl.reg_src, Vdut_fred_types::REG_SRC_PC_IMM);
}

TEST_F(CtrlUnitTestbench, CtrlUnit2_JumpAndLink) {
    Vdut_ctrl_id_ex_t__struct__0 ctrl;
    const int instr = 0x5b7b60ef;  // jal x1, 0xb6db6
    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.branch, Vdut_fred_types::BRANCH_JAL);
    EXPECT_EQ(ctrl.reg_src, Vdut_fred_types::REG_SRC_PC);
}

TEST_F(CtrlUnitTestbench, CtrlUnit3_JumpAndLinkRegister) {
    Vdut_ctrl_id_ex_t__struct__0 ctrl;
    const int instr = 0x7e708067;  // jalr x0, x1, 0x7e7
    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.branch, Vdut_fred_types::BRANCH_JALR);
    EXPECT_EQ(ctrl.reg_src, Vdut_fred_types::REG_SRC_PC);
}

TEST_F(CtrlUnitTestbench, CtrlUnit4_BranchEq) {
    Vdut_ctrl_id_ex_t__struct__0 ctrl;
    const int instr = 0x2a7305e3;  // beq t1, t2, 0xaaa

    bool alu_eq = true;
    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.alu_op, Vdut_fred_types::ALU_SUB);
    EXPECT_EQ(ctrl.alu_src, ALUSrc::rs2);

    EXPECT_EQ(ctrl.reg_we, false);

    alu_eq = false;
    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.alu_op, Vdut_fred_types::ALU_SUB);
    EXPECT_EQ(ctrl.alu_src, ALUSrc::rs2);

    EXPECT_EQ(ctrl.reg_we, false);
}

TEST_F(CtrlUnitTestbench, CtrlUnit5_BranchNotEq) {
    Vdut_ctrl_id_ex_t__struct__0 ctrl;
    const int instr = 0x2a7315e3;  // bne t1, t2, 0xaaa

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.alu_op, Vdut_fred_types::ALU_SUB);
    EXPECT_EQ(ctrl.alu_src, ALUSrc::rs2);

    EXPECT_EQ(ctrl.reg_we, false);

    bool alu_eq = true;
    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.alu_op, Vdut_fred_types::ALU_SUB);
    EXPECT_EQ(ctrl.alu_src, ALUSrc::rs2);

    EXPECT_EQ(ctrl.reg_we, false);
}

TEST_F(CtrlUnitTestbench, CtrlUnit6_BranchLessThan) {
    Vdut_ctrl_id_ex_t__struct__0 ctrl;
    const int instr = 0x00734063;  // blt t1, t2, 0

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.alu_op, Vdut_fred_types::ALU_SLT);
    EXPECT_EQ(ctrl.alu_src, ALUSrc::rs2);

    EXPECT_EQ(ctrl.reg_we, false);

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.alu_op, Vdut_fred_types::ALU_SLT);
    EXPECT_EQ(ctrl.alu_src, ALUSrc::rs2);

    EXPECT_EQ(ctrl.reg_we, false);

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.alu_op, Vdut_fred_types::ALU_SLT);
    EXPECT_EQ(ctrl.alu_src, ALUSrc::rs2);

    EXPECT_EQ(ctrl.reg_we, false);

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.alu_op, Vdut_fred_types::ALU_SLT);
    EXPECT_EQ(ctrl.alu_src, ALUSrc::rs2);

    EXPECT_EQ(ctrl.reg_we, false);
}

TEST_F(CtrlUnitTestbench, CtrlUnit7_BranchGreaterThanOrEqual) {
    Vdut_ctrl_id_ex_t__struct__0 ctrl;
    const int instr = 0x00735063;  // bge t1, t2, 0

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.alu_op, Vdut_fred_types::ALU_SLT);
    EXPECT_EQ(ctrl.alu_src, ALUSrc::rs2);

    EXPECT_EQ(ctrl.reg_we, false);

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.alu_op, Vdut_fred_types::ALU_SLT);
    EXPECT_EQ(ctrl.alu_src, ALUSrc::rs2);

    EXPECT_EQ(ctrl.reg_we, false);

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.alu_op, Vdut_fred_types::ALU_SLT);
    EXPECT_EQ(ctrl.alu_src, ALUSrc::rs2);

    EXPECT_EQ(ctrl.reg_we, false);

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.alu_op, Vdut_fred_types::ALU_SLT);
    EXPECT_EQ(ctrl.alu_src, ALUSrc::rs2);

    EXPECT_EQ(ctrl.reg_we, false);
}

TEST_F(CtrlUnitTestbench, CtrlUnit8_BranchLessThanUnsigned) {
    Vdut_ctrl_id_ex_t__struct__0 ctrl;
    const int instr = 0x00736063;  // bltu t1, t2, 0

    // rs1 > rs2

    bool alu_eq = false;

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.alu_op, Vdut_fred_types::ALU_SLTU);
    EXPECT_EQ(ctrl.alu_src, ALUSrc::rs2);

    EXPECT_EQ(ctrl.reg_we, false);

    // rs1 < rs2
    alu_eq = false;

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.alu_op, Vdut_fred_types::ALU_SLTU);
    EXPECT_EQ(ctrl.alu_src, ALUSrc::rs2);

    EXPECT_EQ(ctrl.reg_we, false);

    // rs1 == rs2
    alu_eq = true;

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.alu_op, Vdut_fred_types::ALU_SLTU);
    EXPECT_EQ(ctrl.alu_src, ALUSrc::rs2);

    EXPECT_EQ(ctrl.reg_we, false);
}

TEST_F(CtrlUnitTestbench, CtrlUnit9_BranchGreaterThanOrEqualUnsigned) {
    Vdut_ctrl_id_ex_t__struct__0 ctrl;
    const int instr = 0x00737063;  // bgeu t1, t2, 0

    // rs1 > rs2
    bool alu_eq = false;

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.alu_op, Vdut_fred_types::ALU_SLTU);
    EXPECT_EQ(ctrl.alu_src, ALUSrc::rs2);

    EXPECT_EQ(ctrl.reg_we, false);

    // rs1 < rs2
    alu_eq = false;

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.alu_op, Vdut_fred_types::ALU_SLTU);
    EXPECT_EQ(ctrl.alu_src, ALUSrc::rs2);

    EXPECT_EQ(ctrl.reg_we, false);

    // rs1 == rs2
    alu_eq = true;

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.alu_op, Vdut_fred_types::ALU_SLTU);
    EXPECT_EQ(ctrl.alu_src, ALUSrc::rs2);

    EXPECT_EQ(ctrl.reg_we, false);
}

TEST_F(CtrlUnitTestbench, CtrlUnit10_LoadByte) {
    Vdut_ctrl_id_ex_t__struct__0 ctrl;
    const int instr = 0x07b00303;  // lb t1, 123(zero)

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.reg_src, Vdut_fred_types::REG_SRC_DMEM);
    EXPECT_EQ(ctrl.reg_we, true);
    EXPECT_EQ(ctrl.data.size, Vdut_fred_types::D_MEM_BYTE);
    EXPECT_EQ(ctrl.data.sign_ext, true);
    EXPECT_EQ(ctrl.data.we, false);
}

TEST_F(CtrlUnitTestbench, CtrlUnit11_LoadHalf) {
    Vdut_ctrl_id_ex_t__struct__0 ctrl;
    const int instr = 0x07b01303;  // lh t1, 123(zero)

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.reg_src, Vdut_fred_types::REG_SRC_DMEM);
    EXPECT_EQ(ctrl.reg_we, true);
    EXPECT_EQ(ctrl.data.size, Vdut_fred_types::D_MEM_HALF);
    EXPECT_EQ(ctrl.data.sign_ext, true);
    EXPECT_EQ(ctrl.data.we, false);
}

TEST_F(CtrlUnitTestbench, CtrlUnit12_LoadWord) {
    Vdut_ctrl_id_ex_t__struct__0 ctrl;
    const int instr = 0x07b02303;  // lw t1, 123(zero)

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.reg_src, Vdut_fred_types::REG_SRC_DMEM);
    EXPECT_EQ(ctrl.reg_we, true);
    EXPECT_EQ(ctrl.data.size, Vdut_fred_types::D_MEM_WORD);
    EXPECT_EQ(ctrl.data.sign_ext, true);
    EXPECT_EQ(ctrl.data.we, false);
}

TEST_F(CtrlUnitTestbench, CtrlUnit13_LoadByteUnsigned) {
    Vdut_ctrl_id_ex_t__struct__0 ctrl;
    const int instr = 0x07b04303;  // lbu t1, 123(zero)

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.reg_src, Vdut_fred_types::REG_SRC_DMEM);
    EXPECT_EQ(ctrl.reg_we, true);
    EXPECT_EQ(ctrl.data.size, Vdut_fred_types::D_MEM_BYTE);
    EXPECT_EQ(ctrl.data.sign_ext, false);
    EXPECT_EQ(ctrl.data.we, false);
}

TEST_F(CtrlUnitTestbench, CtrlUnit14_LoadHalfUnsigned) {
    Vdut_ctrl_id_ex_t__struct__0 ctrl;
    const int instr = 0x07b05303;  // lhu t1, 123(zero)

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.reg_src, Vdut_fred_types::REG_SRC_DMEM);
    EXPECT_EQ(ctrl.reg_we, true);
    EXPECT_EQ(ctrl.data.size, Vdut_fred_types::D_MEM_HALF);
    EXPECT_EQ(ctrl.data.sign_ext, false);
    EXPECT_EQ(ctrl.data.we, false);
}

TEST_F(CtrlUnitTestbench, CtrlUnit15_StoreByte) {
    Vdut_ctrl_id_ex_t__struct__0 ctrl;
    const int instr = 0x06600da3;  // sb t1, 123(zero)

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.reg_we, false);
    EXPECT_EQ(ctrl.data.size, Vdut_fred_types::D_MEM_BYTE);
    EXPECT_EQ(ctrl.data.we, true);
}

TEST_F(CtrlUnitTestbench, CtrlUnit16_StoreHalf) {
    Vdut_ctrl_id_ex_t__struct__0 ctrl;
    const int instr = 0x06601da3;  // sh t1, 123(zero)

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.reg_we, false);
    EXPECT_EQ(ctrl.data.size, Vdut_fred_types::D_MEM_HALF);
    EXPECT_EQ(ctrl.data.we, true);
}

TEST_F(CtrlUnitTestbench, CtrlUnit17_StoreWord) {
    Vdut_ctrl_id_ex_t__struct__0 ctrl;
    const int instr = 0x06602da3;  // sw t1, 123(zero)

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.reg_we, false);
    EXPECT_EQ(ctrl.data.size, Vdut_fred_types::D_MEM_WORD);
    EXPECT_EQ(ctrl.data.we, true);
}

TEST_F(CtrlUnitTestbench, CtrlUnit18_AddImmediate) {
    Vdut_ctrl_id_ex_t__struct__0 ctrl;
    const int instr = 0x55530393;  // addi t2, t1, 0x555
    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.alu_op, Vdut_fred_types::ALU_ADD);
    EXPECT_EQ(ctrl.alu_src, ALUSrc::imm);

    EXPECT_EQ(ctrl.reg_src, Vdut_fred_types::REG_SRC_ALU);
    EXPECT_EQ(ctrl.reg_we, true);
}

TEST_F(CtrlUnitTestbench, CtrlUnit19_SetBitWhenLessThanImmediate) {
    Vdut_ctrl_id_ex_t__struct__0 ctrl;
    const int instr = 0x07b3a313;  // slti t1, t2, 123

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.alu_op, Vdut_fred_types::ALU_SLT);
    EXPECT_EQ(ctrl.alu_src, ALUSrc::imm);
    EXPECT_EQ(ctrl.reg_we, true);
    EXPECT_EQ(ctrl.reg_src, Vdut_fred_types::REG_SRC_ALU);
}

TEST_F(CtrlUnitTestbench, CtrlUnit20_SetBitWhenLessThanImmediateUnsigned) {
    Vdut_ctrl_id_ex_t__struct__0 ctrl;
    const int instr = 0x07b3b313;  // sltiu t1, t2, 123

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.alu_op, Vdut_fred_types::ALU_SLTU);
    EXPECT_EQ(ctrl.alu_src, ALUSrc::imm);
    EXPECT_EQ(ctrl.reg_we, true);
    EXPECT_EQ(ctrl.reg_src, Vdut_fred_types::REG_SRC_ALU);
}

TEST_F(CtrlUnitTestbench, CtrlUnit21_ExclusiveOrImmediate) {
    Vdut_ctrl_id_ex_t__struct__0 ctrl;
    const int instr = 0x07b3c313;  // xori t1, t2, 123

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.alu_op, Vdut_fred_types::ALU_XOR);
    EXPECT_EQ(ctrl.alu_src, ALUSrc::imm);
    EXPECT_EQ(ctrl.reg_we, true);
    EXPECT_EQ(ctrl.reg_src, Vdut_fred_types::REG_SRC_ALU);
}

TEST_F(CtrlUnitTestbench, CtrlUnit22_OrImmediate) {
    Vdut_ctrl_id_ex_t__struct__0 ctrl;
    const int instr = 0x07b3e313;  // ori t1, t2, 123

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.alu_op, Vdut_fred_types::ALU_OR);
    EXPECT_EQ(ctrl.alu_src, ALUSrc::imm);
    EXPECT_EQ(ctrl.reg_we, true);
    EXPECT_EQ(ctrl.reg_src, Vdut_fred_types::REG_SRC_ALU);
}

TEST_F(CtrlUnitTestbench, CtrlUnit23_AndImmediate) {
    Vdut_ctrl_id_ex_t__struct__0 ctrl;
    const int instr = 0x07b3f313;  // ori t1, t2, 123

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.alu_op, Vdut_fred_types::ALU_AND);
    EXPECT_EQ(ctrl.alu_src, ALUSrc::imm);
    EXPECT_EQ(ctrl.reg_we, true);
    EXPECT_EQ(ctrl.reg_src, Vdut_fred_types::REG_SRC_ALU);
}

TEST_F(CtrlUnitTestbench, CtrlUnit24_ShiftLogicalLeftImmediate) {
    Vdut_ctrl_id_ex_t__struct__0 ctrl;
    const int instr = 0x00c39313;  // slli t1, t2, 12

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.alu_op, Vdut_fred_types::ALU_SLL);
    EXPECT_EQ(ctrl.alu_src, ALUSrc::imm);
    EXPECT_EQ(ctrl.reg_we, true);
    EXPECT_EQ(ctrl.reg_src, Vdut_fred_types::REG_SRC_ALU);
}

TEST_F(CtrlUnitTestbench, CtrlUnit25_ShiftLogicalRightImmediate) {
    Vdut_ctrl_id_ex_t__struct__0 ctrl;
    const int instr = 0x00c3d313;  // srli t1, t2, 12

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.alu_op, Vdut_fred_types::ALU_SRL);
    EXPECT_EQ(ctrl.alu_src, ALUSrc::imm);
    EXPECT_EQ(ctrl.reg_we, true);
    EXPECT_EQ(ctrl.reg_src, Vdut_fred_types::REG_SRC_ALU);
}

TEST_F(CtrlUnitTestbench, CtrlUnit26_ShiftArithmeticRightImmediate) {
    Vdut_ctrl_id_ex_t__struct__0 ctrl;
    const int instr = 0x40c3d313;  // srai t1, t2, 12

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.alu_op, Vdut_fred_types::ALU_SRA);
    EXPECT_EQ(ctrl.alu_src, ALUSrc::imm);
    EXPECT_EQ(ctrl.reg_we, true);
    EXPECT_EQ(ctrl.reg_src, Vdut_fred_types::REG_SRC_ALU);
}

TEST_F(CtrlUnitTestbench, CtrlUnit27_Add) {
    Vdut_ctrl_id_ex_t__struct__0 ctrl;
    const int instr = 0x01c38333;  // add t1, t2, t3

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.alu_op, Vdut_fred_types::ALU_ADD);
    EXPECT_EQ(ctrl.alu_src, ALUSrc::rs2);
    EXPECT_EQ(ctrl.reg_we, true);
    EXPECT_EQ(ctrl.reg_src, Vdut_fred_types::REG_SRC_ALU);
}

TEST_F(CtrlUnitTestbench, CtrlUnit28_Subtract) {
    Vdut_ctrl_id_ex_t__struct__0 ctrl;
    const int instr = 0x41c38333;  // sub t1, t2, t3

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.alu_op, Vdut_fred_types::ALU_SUB);
    EXPECT_EQ(ctrl.alu_src, ALUSrc::rs2);
    EXPECT_EQ(ctrl.reg_we, true);
    EXPECT_EQ(ctrl.reg_src, Vdut_fred_types::REG_SRC_ALU);
}

TEST_F(CtrlUnitTestbench, CtrlUnit29_ShiftLogicalLeft) {
    Vdut_ctrl_id_ex_t__struct__0 ctrl;
    const int instr = 0x01c39333;  // sll t1, t2, t3

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.alu_op, Vdut_fred_types::ALU_SLL);
    EXPECT_EQ(ctrl.alu_src, ALUSrc::rs2);
    EXPECT_EQ(ctrl.reg_we, true);
    EXPECT_EQ(ctrl.reg_src, Vdut_fred_types::REG_SRC_ALU);
}

TEST_F(CtrlUnitTestbench, CtrlUnit30_SetBitWhenLessThan) {
    Vdut_ctrl_id_ex_t__struct__0 ctrl;
    const int instr = 0x01c3a333;  // slt t1, t2, t3

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.alu_op, Vdut_fred_types::ALU_SLT);
    EXPECT_EQ(ctrl.alu_src, ALUSrc::rs2);
    EXPECT_EQ(ctrl.reg_we, true);
    EXPECT_EQ(ctrl.reg_src, Vdut_fred_types::REG_SRC_ALU);
}

TEST_F(CtrlUnitTestbench, CtrlUnit31_SetBitWhenLessThanUnsigned) {
    Vdut_ctrl_id_ex_t__struct__0 ctrl;
    const int instr = 0x01c3b333;  // sltu t1, t2, t3

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.alu_op, Vdut_fred_types::ALU_SLTU);
    EXPECT_EQ(ctrl.alu_src, ALUSrc::rs2);
    EXPECT_EQ(ctrl.reg_we, true);
    EXPECT_EQ(ctrl.reg_src, Vdut_fred_types::REG_SRC_ALU);
}

TEST_F(CtrlUnitTestbench, CtrlUnit32_ExclusiveOr) {
    Vdut_ctrl_id_ex_t__struct__0 ctrl;
    const int instr = 0x01c3c333;  // xor t1, t2, t3

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.alu_op, Vdut_fred_types::ALU_XOR);
    EXPECT_EQ(ctrl.alu_src, ALUSrc::rs2);
    EXPECT_EQ(ctrl.reg_we, true);
    EXPECT_EQ(ctrl.reg_src, Vdut_fred_types::REG_SRC_ALU);
}

TEST_F(CtrlUnitTestbench, CtrlUnit33_ShiftLogicalRight) {
    Vdut_ctrl_id_ex_t__struct__0 ctrl;
    const int instr = 0x01c3d333;  // srl t1, t2, t3

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.alu_op, Vdut_fred_types::ALU_SRL);
    EXPECT_EQ(ctrl.alu_src, ALUSrc::rs2);
    EXPECT_EQ(ctrl.reg_we, true);
    EXPECT_EQ(ctrl.reg_src, Vdut_fred_types::REG_SRC_ALU);
}

TEST_F(CtrlUnitTestbench, CtrlUnit34_ShiftArithmeticRight) {
    Vdut_ctrl_id_ex_t__struct__0 ctrl;
    const int instr = 0x41c3d333;  // sra t1, t2, t3

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.alu_op, Vdut_fred_types::ALU_SRA);
    EXPECT_EQ(ctrl.alu_src, ALUSrc::rs2);
    EXPECT_EQ(ctrl.reg_we, true);
    EXPECT_EQ(ctrl.reg_src, Vdut_fred_types::REG_SRC_ALU);
}

TEST_F(CtrlUnitTestbench, CtrlUnit35_Or) {
    Vdut_ctrl_id_ex_t__struct__0 ctrl;
    const int instr = 0x01c3e333;  // or t1, t2, t3

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.alu_op, Vdut_fred_types::ALU_OR);
    EXPECT_EQ(ctrl.alu_src, ALUSrc::rs2);
    EXPECT_EQ(ctrl.reg_we, true);
    EXPECT_EQ(ctrl.reg_src, Vdut_fred_types::REG_SRC_ALU);
}

TEST_F(CtrlUnitTestbench, CtrlUnit36_And) {
    Vdut_ctrl_id_ex_t__struct__0 ctrl;
    const int instr = 0x01c3f333;  // and t1, t2, t3

    RUN(instr, ctrl);

    EXPECT_EQ(ctrl.alu_op, Vdut_fred_types::ALU_AND);
    EXPECT_EQ(ctrl.alu_src, ALUSrc::rs2);
    EXPECT_EQ(ctrl.reg_we, true);
    EXPECT_EQ(ctrl.reg_src, Vdut_fred_types::REG_SRC_ALU);
}

#pragma endregion

int main(int argc, char** argv) {
    top = new Vdut;
    tfp = new VerilatedVcdC;

    Verilated::traceEverOn(true);
    top->trace(tfp, 99);
    tfp->open("waveform.vcd");

    testing::InitGoogleTest(&argc, argv);
    auto res = RUN_ALL_TESTS();

    top->final();
    tfp->close();

    delete top;
    delete tfp;

    return res;
}
