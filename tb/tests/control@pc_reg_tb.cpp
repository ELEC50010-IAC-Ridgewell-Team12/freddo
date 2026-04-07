/**
 * Verifies behaviour of PC register, exits with 0 on success.
 */

#include "standard_testbench.h"

Vdut* top;
VerilatedVcdC* tfp;

class PCRegTestbench : public StandardTestbench {
   protected:
    void initialiseInputs() override {
        top->clk = 0;
        top->rst = 0;
        top->next = 0;
        top->en = 1;
    }
};

TEST_F(PCRegTestbench, PCReg0_IncreaseBy4) {
    const int incr = 4;
    const int iterations = 10;

    top->rst = 1;
    top->clk = 1;
    top->eval();
    top->rst = 0;
    top->clk = 0;
    top->eval();

    for (int i = 0; i < iterations; i++) {
        top->next = top->pc + incr;
        top->clk = 1;
        top->eval();
        top->clk = 0;
        top->eval();
        EXPECT_EQ(top->pc, (i + 1) * incr);
    }
}

TEST_F(PCRegTestbench, PCReg0_IncreaseBy4Reset) {
    const int incr = 4;
    const int iterations = 10;

    top->rst = 1;
    top->clk = 1;
    top->eval();
    top->rst = 0;
    top->clk = 0;
    top->eval();

    for (int i = 0; i < iterations; i++) {
        top->next = top->pc + incr;
        top->clk = 1;
        top->eval();
        top->clk = 0;
        top->eval();
        EXPECT_EQ(top->pc, (i + 1) * incr);
    }

    top->rst = 1;
    top->clk = 1;
    top->eval();
    top->clk = 0;
    top->eval();

    EXPECT_EQ(top->pc, 0);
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
