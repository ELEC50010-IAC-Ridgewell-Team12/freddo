/**
 * Verifies behaviour of PC register, exits with 0 on success.
 */

#include <algorithm>

#include "Vdut_fred_types.h"
#include "standard_testbench.h"

Vdut* top;
VerilatedVcdC* tfp;

// Two-level predictor
#define FSM_MAX 3

#define RUN(_pc, _branch_taken, _branch_type, _fsm, _branch_target) \
    top->clk = 0;                                                   \
    top->we = 1;                                                    \
    top->branch_taken = _branch_taken;                              \
    top->branch_type = _branch_type;                                \
    top->fsm_in = _fsm;                                             \
    top->branch_instr_addr = _pc;                                   \
    top->branch_target = _branch_target;                            \
    top->eval();                                                    \
    top->clk = 1;                                                   \
    top->eval();                                                    \
    top->clk = 0;                                                   \
    top->we = 0;                                                    \
    top->pc = _pc;                                                  \
    top->eval();                                                    \
    top->clk = 1;                                                   \
    top->eval();

class BranchPredUniTestbench : public StandardTestbench {
   protected:
    void initialiseInputs() override {
        top->clk = 0;
        top->rst = 0;
        top->pc = 0;
        top->we = 0;
    }
};

TEST_F(BranchPredUniTestbench, BPU0_None) {
    const int pc = 0x1000;
    const bool taken = false;
    const Vdut_fred_types::branch_e type = Vdut_fred_types::BRANCH_NONE;
    const int fsm = 2;
    const int target = 0x1004;  // no branch: pc = pc + 4

    RUN(pc, taken, type, fsm, target);

    EXPECT_EQ(top->pred_taken, taken);
    EXPECT_EQ(top->pred_npc, target);
}

TEST_F(BranchPredUniTestbench, BPU1_JumpAndLink) {
    const int pc = 0x1000;
    const bool taken = true;
    const Vdut_fred_types::branch_e type = Vdut_fred_types::BRANCH_JAL;
    const int fsm = 2;
    const int target = 0x1030;

    RUN(pc, taken, type, fsm, target);

    EXPECT_EQ(top->pred_taken, taken);
    EXPECT_EQ(top->pred_npc, target);
}

TEST_F(BranchPredUniTestbench, BPU2_JumpAndLinkRegister) {
    const int pc = 0x1000;
    const bool taken = true;
    const Vdut_fred_types::branch_e type = Vdut_fred_types::BRANCH_JALR;
    const int fsm = 2;
    const int target = 0x1030;

    RUN(pc, taken, type, fsm, target);

    EXPECT_EQ(top->pred_taken, taken);
    EXPECT_EQ(top->pred_npc, target);
}

TEST_F(BranchPredUniTestbench, BPU3_BranchTaken) {
    const int pc = 0x1000;
    const bool taken = true;
    const Vdut_fred_types::branch_e type = Vdut_fred_types::BRANCH_BR;
    int fsm = 2;
    const int target = 0x1030;

    RUN(pc, taken, type, fsm, target);

    EXPECT_EQ(top->pred_taken, taken);
    EXPECT_EQ(top->pred_npc, target);
    EXPECT_EQ(top->fsm_out, std::min(fsm + 1, FSM_MAX));
    fsm = top->fsm_out;

    RUN(pc, taken, type, fsm, target);

    EXPECT_EQ(top->pred_taken, taken);
    EXPECT_EQ(top->pred_npc, target);
    EXPECT_EQ(top->fsm_out, std::min(fsm + 1, FSM_MAX));
    fsm = top->fsm_out;
}

TEST_F(BranchPredUniTestbench, BP4_BranchNotTaken) {
    const int pc = 0x1000;
    const bool taken = false;
    const Vdut_fred_types::branch_e type = Vdut_fred_types::BRANCH_BR;
    int fsm = 2;
    const int target = 0x1030;

    RUN(pc, taken, type, fsm, target);

    EXPECT_EQ(top->pred_taken, taken);
    EXPECT_EQ(top->pred_npc, target);
    EXPECT_EQ(top->fsm_out, std::max(fsm - 1, 0));
    fsm = top->fsm_out;

    RUN(pc, taken, type, fsm, target);

    EXPECT_EQ(top->pred_taken, taken);
    EXPECT_EQ(top->pred_npc, target);
    EXPECT_EQ(top->fsm_out, std::max(fsm - 1, 0));
    fsm = top->fsm_out;

    RUN(pc, taken, type, fsm, target);

    EXPECT_EQ(top->pred_taken, taken);
    EXPECT_EQ(top->pred_npc, target);
    EXPECT_EQ(top->fsm_out, std::max(fsm - 1, 0));
    fsm = top->fsm_out;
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
