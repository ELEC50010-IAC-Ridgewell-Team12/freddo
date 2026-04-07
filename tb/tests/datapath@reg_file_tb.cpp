/**
 * Verifies behaviour of register file, exists with 0 on success.
 */

#include "standard_testbench.h"

Vdut* top;
VerilatedVcdC* tfp;

#define WRITE(_ad3, _wd3) \
    top->clk = 0;         \
    top->we3 = 1;         \
    top->ad3 = _ad3;      \
    top->wd3 = _wd3;      \
    top->eval();          \
    top->clk = 1;         \
    top->eval();          \
    top->clk = 0;         \
    top->eval();          \
    top->we3 = 0;

#define READ(_ad1)   \
    top->ad1 = _ad1; \
    top->eval();     \
    top->clk = 1;    \
    top->eval();

class RegFileTestbench : public StandardTestbench {
   protected:
    void initialiseInputs() override {
        top->clk = 0;
        top->ad1 = 0;
        top->ad2 = 0;
        top->ad3 = 0;
        top->we3 = 0;
        top->wd3 = 0;
    }
};

TEST_F(RegFileTestbench, RegFile0_ReadWrite) {
    int val = 0x1234ABCD;
    int reg = 1;

    WRITE(reg, val);
    READ(reg);

    EXPECT_EQ(top->rd1, val);
}

TEST_F(RegFileTestbench, RegFile1_ReadWriteAllRegisters) {
    int val = 0x1234ABCD;

    for (int reg = 1; reg < 32; reg++) {
        WRITE(reg, val + reg);
        READ(reg);
        EXPECT_EQ(top->rd1, val + reg);
    }
}

TEST_F(RegFileTestbench, RegFile2_ZeroRegisterBehaviour) {
    int val = 0x1234ABCD;

    WRITE(0, val);
    READ(0);

    EXPECT_EQ(top->rd1, 0);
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
