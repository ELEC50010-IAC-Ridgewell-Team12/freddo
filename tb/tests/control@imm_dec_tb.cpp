/**
 * Verifies behaviour of immediate decoder, exits with 0 on success.
 */

#include "standard_testbench.h"

Vdut* top;
VerilatedVcdC* tfp;

#define RUN(_instr)      \
    top->instr = _instr; \
    top->eval();

class ImmDecTestbench : public StandardTestbench {
   protected:
    void initialiseInputs() override { top->instr = 0; }
};

TEST_F(ImmDecTestbench, ImmDec0_LoadByte) {
    const int instr = 0x07b00303;  // lb t1, 123(zero)    (I type)
    RUN(instr);

    EXPECT_EQ(top->imm, 123);
}

TEST_F(ImmDecTestbench, ImmDec1_LoadHalf) {
    const int instr = 0x07b01303;  // lh t1, 123(zero)    (I type)
    RUN(instr);

    EXPECT_EQ(top->imm, 123);
}

TEST_F(ImmDecTestbench, ImmDec2_LoadWord) {
    const int instr = 0x07b02303;  // lw t1, 123(zero)    (I type)
    RUN(instr);

    EXPECT_EQ(top->imm, 123);
}

TEST_F(ImmDecTestbench, ImmDec3_AddImmediate) {
    const int instr = 0x07b38313;  // addi t1, t2, 123    (I type)
    RUN(instr);

    EXPECT_EQ(top->imm, 123);
}

TEST_F(ImmDecTestbench, ImmDec4_JumpAndLinkImmediate) {
    const int instr = 0x07b38367;  // jalr t1, t2, 123    (I type)
    RUN(instr);

    EXPECT_EQ(top->imm, 123);
}

TEST_F(ImmDecTestbench, ImmDec5_Add) {
    const int instr = 0x01c38333;  // add t1, t2, t3      (R type)
    RUN(instr);

    EXPECT_EQ(top->imm, 0);
}

TEST_F(ImmDecTestbench, ImmDec6_AddUpperImmediateToProgramCounter) {
    const int instr = 0x0007b317;  // auipc t1, 123       (U type)
    RUN(instr);

    EXPECT_EQ(top->imm, 123 << 12);
}

TEST_F(ImmDecTestbench, ImmDec7_LoadUpperImmediate) {
    const int instr = 0x00aa0337;  // lui t1, 0xaa0       (U type)
    RUN(instr);

    EXPECT_EQ(top->imm, 0xaa0 << 12);
}

TEST_F(ImmDecTestbench, ImmDec8_StoreWord) {
    const int instr = 0x06602da3;  // sw t1, 123(zero)   (S type)
    RUN(instr);

    EXPECT_EQ(top->imm, 123);
}

TEST_F(ImmDecTestbench, ImmDec9_StoreHalf) {
    const int instr = 0x06601da3;  // sh t1, 123(zero)   (S type)
    RUN(instr);

    EXPECT_EQ(top->imm, 123);
}

TEST_F(ImmDecTestbench, ImmDec10_StoreByte) {
    const int instr = 0x06600da3;  // sb t1, 123(zero)   (S type)
    RUN(instr);

    EXPECT_EQ(top->imm, 123);
}

TEST_F(ImmDecTestbench, ImmDec11_Branch) {
    const int instr = 0x80735063;  // bge x6, x7, -4096  (B type)
    RUN(instr);

    EXPECT_EQ(top->imm, 0xFFFFF000);
}

TEST_F(ImmDecTestbench, ImmDec12_JumpAndLink) {
    const int instr = 0x07a0036f;  // jal t1, 122        (J type)
    RUN(instr);

    EXPECT_EQ(top->imm, 122);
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
