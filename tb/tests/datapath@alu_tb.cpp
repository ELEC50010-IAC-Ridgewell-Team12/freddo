/**
 * Verifies results of ALU. exits with 0 on success.
 */

#include "Vdut_fred_types.h"
#include "standard_testbench.h"

Vdut* top;
VerilatedVcdC* tfp;

class ALUTestbench : public StandardTestbench {
   protected:
    void initialiseInputs() override {
        top->op1 = 0;
        top->op2 = 0;
        top->opcode = 0;
    }
};

TEST_F(ALUTestbench, ALU0_ZeroResult) {
    top->op1 = 0;
    top->op2 = 0;
    top->opcode = Vdut_fred_types::ALU_ADD;

    top->eval();

    EXPECT_EQ(top->result, 0);
    EXPECT_EQ(top->eq, 1);
}

TEST_F(ALUTestbench, ALU1_SimpleAddition) {
    top->op1 = 2135;
    top->op2 = 1234;
    top->opcode = Vdut_fred_types::ALU_ADD;

    top->eval();

    EXPECT_EQ(top->result, 3369);
    EXPECT_EQ(top->eq, 0);
}

TEST_F(ALUTestbench, ALU2_OverflowAddition) {
    top->op1 = 4294967295;
    top->op2 = 4294967295;
    top->opcode = Vdut_fred_types::ALU_ADD;

    top->eval();

    EXPECT_EQ(top->result, (unsigned int)-2);
    EXPECT_EQ(top->eq, 0);
}

TEST_F(ALUTestbench, ALU3_SignedOverflow) {
    top->op1 = 2147483647;
    top->op2 = 2147483647;
    top->opcode = Vdut_fred_types::ALU_ADD;

    top->eval();

    EXPECT_EQ(top->result, (unsigned int)-2);
    EXPECT_EQ(top->eq, 0);
}

TEST_F(ALUTestbench, ALU4_SimpleSubtraction) {
    top->op1 = 32;
    top->op2 = 24;
    top->opcode = Vdut_fred_types::ALU_SUB;

    top->eval();

    EXPECT_EQ(top->result, 8);
    EXPECT_EQ(top->eq, 0);

    top->op1 = 24;
    top->op2 = 32;

    top->eval();

    EXPECT_EQ(top->result, -8);
    EXPECT_EQ(top->eq, 0);
}

TEST_F(ALUTestbench, ALU5_NegativeSubtraction) {
    top->op1 = -8;
    top->op2 = 24;
    top->opcode = Vdut_fred_types::ALU_SUB;

    top->eval();

    EXPECT_EQ(top->result, -32);
    EXPECT_EQ(top->eq, 0);

    top->op1 = -24;
    top->op2 = 8;

    top->eval();

    EXPECT_EQ(top->result, -32);
    EXPECT_EQ(top->eq, 0);
}

TEST_F(ALUTestbench, ALU6_MoreNegativeSubtraction) {
    top->op1 = 8;
    top->op2 = -24;
    top->opcode = Vdut_fred_types::ALU_SUB;

    top->eval();

    EXPECT_EQ(top->result, 32);
    EXPECT_EQ(top->eq, 0);

    top->op1 = 24;
    top->op2 = -8;

    top->eval();

    EXPECT_EQ(top->result, 32);
    EXPECT_EQ(top->eq, 0);
}

TEST_F(ALUTestbench, ALU7_AllNegativeSubtraction) {
    top->op1 = -8;
    top->op2 = -24;
    top->opcode = Vdut_fred_types::ALU_SUB;

    top->eval();

    EXPECT_EQ(top->result, 16);
    EXPECT_EQ(top->eq, 0);

    top->op1 = -24;
    top->op2 = -8;

    top->eval();

    EXPECT_EQ(top->result, -16);
    EXPECT_EQ(top->eq, 0);
}

TEST_F(ALUTestbench, ALU8_BitwiseAnd) {
    top->op1 = 0xFEAC43F0;
    top->op2 = 0x0EA00000;
    top->opcode = Vdut_fred_types::ALU_AND;

    top->eval();

    EXPECT_EQ(top->result, 0x0EA00000);
    EXPECT_EQ(top->eq, 0);
}

TEST_F(ALUTestbench, ALU9_BitwiseOr) {
    top->op1 = 0xFF00FF00;
    top->op2 = 0x00FF00F0;
    top->opcode = Vdut_fred_types::ALU_OR;

    top->eval();

    EXPECT_EQ(top->result, 0xFFFFFFF0);
    EXPECT_EQ(top->eq, 0);
}

TEST_F(ALUTestbench, ALU10_BitwiseXor) {
    top->op1 = 0xAAAAAAAA;
    top->op2 = 0xAAAAAAAA;
    top->opcode = Vdut_fred_types::ALU_XOR;

    top->eval();

    EXPECT_EQ(top->result, 0);
    EXPECT_EQ(top->eq, 1);  // XOR with self -> 0
}

TEST_F(ALUTestbench, ALU11_LogicalShiftLeft) {
    top->op1 = 0xFF00FF00;
    top->op2 = 3;
    top->opcode = Vdut_fred_types::ALU_SLL;

    top->eval();

    EXPECT_EQ(top->result, 0xF807F800);
    EXPECT_EQ(top->eq, 0);
}

TEST_F(ALUTestbench, ALU12_LogicalShiftRight) {
    top->op1 = 0x14DA4E76;
    top->op2 = 7;
    top->opcode = Vdut_fred_types::ALU_SRL;

    top->eval();

    EXPECT_EQ(top->result, 0x0029B49C);
    EXPECT_EQ(top->eq, 0);
}

TEST_F(ALUTestbench, ALU13_ArithmeticShiftRight) {
    top->op1 = 0xFF8105E2;
    top->op2 = 14;
    top->opcode = Vdut_fred_types::ALU_SRA;

    top->eval();

    EXPECT_EQ(top->result, 0xFFFFFE04);
    EXPECT_EQ(top->eq, 0);
}

TEST_F(ALUTestbench, ALU14_SignedLessThan) {
    top->op1 = -3;
    top->op2 = 1;
    top->opcode = Vdut_fred_types::ALU_SLT;

    top->eval();

    EXPECT_EQ(top->result, 1);
    EXPECT_EQ(top->eq, 0);
}

TEST_F(ALUTestbench, ALU15_UnsignedLessThan) {
    top->op1 = 14;
    top->op2 = 6;
    top->opcode = Vdut_fred_types::ALU_SLTU;

    top->eval();

    EXPECT_EQ(top->result, 0);
    EXPECT_EQ(top->eq, 1);
}

TEST_F(ALUTestbench, ALU16_UnsignedLessThan) {
    top->op1 = 0x7FFFFFFF;  // Maximum signed integer
    top->op2 = -1;          // 0xFFFFFFFF
    top->opcode = Vdut_fred_types::ALU_SLTU;

    top->eval();

    EXPECT_EQ(top->result, 1);
    EXPECT_EQ(top->eq, 0);
}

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
