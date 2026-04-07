/**
 * Verifies behaviour of jumpbox, exits with 0 on success.
 */

#include "Vdut_fred_types.h"
#include "Vdut_isa_types.h"
#include "standard_testbench.h"

Vdut* top;
VerilatedVcdC* tfp;

#define RUN(_pc_id, _pc_ex, _res_ex, _pc_plus_four_ex, _pc_plus_imm_ex,      \
            _pc_plus_imm_id, _branch_id, _branch_ex, _branch_taken_ex, _fsm) \
    top->pc_id = _pc_id;                                                     \
    top->pc_ex = _pc_ex;                                                     \
    top->res_ex = _res_ex;                                                   \
    top->pc_plus_four_ex = _pc_plus_four_ex;                                 \
    top->pc_plus_imm_ex = _pc_plus_imm_ex;                                   \
    top->pc_plus_imm_id = _pc_plus_imm_id;                                   \
    top->branch_id = _branch_id;                                             \
    top->branch_ex = _branch_ex;                                             \
    top->branch_taken_ex = _branch_taken_ex;                                 \
    top->in_fsm = _fsm;                                                      \
    top->eval();

class JumpboxTestbench : public StandardTestbench {
   protected:
    void initialiseInputs() override {
        top->pc_id = 0;
        top->pc_ex = 0;
        top->res_ex = 0;
        top->pc_plus_four_ex = 0;
        top->pc_plus_imm_ex = 0;
        top->pc_plus_imm_id = 0;
        top->branch_id = 0;
        top->branch_ex = 0;
        top->branch_taken_ex = 0;
        top->fsm = 0;
    }
};

TEST_F(JumpboxTestbench, Jumpbox0_AllNoBranch) {
    int pc_id = 4;
    int pc_ex = 0;
    int res_ex = 5;
    int pc_plus_four_ex = 4;
    int pc_plus_imm_ex = 5;
    int pc_plus_imm_id = 11;

    int branch_id = Vdut_fred_types::BRANCH_NONE;
    int branch_ex = Vdut_fred_types::BRANCH_NONE;
    int branch_taken_ex = 0;

    int fsm = 0;  // Just an example FSM, not tested here

    RUN(pc_id, pc_ex, res_ex, pc_plus_four_ex, pc_plus_imm_ex, pc_plus_imm_id,
        branch_id, branch_ex, branch_taken_ex, fsm);

    EXPECT_EQ(top->num_flush_cycles, 0);
    EXPECT_EQ(top->miss, 0);

    EXPECT_EQ(top->we, 0);
    EXPECT_EQ(top->branch_taken, 0);
    EXPECT_EQ(top->branch_instr_addr, pc_ex);
    EXPECT_EQ(top->fsm, fsm);
    EXPECT_EQ(top->branch_type, Vdut_fred_types::BRANCH_NONE);
    EXPECT_EQ(top->bpu_branch_target, pc_plus_four_ex);
}

TEST_F(JumpboxTestbench, Jumpbox1_EXHitTaken_IDNothing) {
    int pc_id = 8;
    int pc_ex = 16;
    int res_ex = -8;
    int pc_plus_four_ex = 20;
    int pc_plus_imm_ex = 8;
    int pc_plus_imm_id = 24;

    int branch_id = Vdut_fred_types::BRANCH_NONE;
    int branch_ex = Vdut_fred_types::BRANCH_BR;
    int branch_taken_ex = 1;

    int fsm = 2;

    RUN(pc_id, pc_ex, res_ex, pc_plus_four_ex, pc_plus_imm_ex, pc_plus_imm_id,
        branch_id, branch_ex, branch_taken_ex, fsm);

    EXPECT_EQ(top->num_flush_cycles, 0);
    EXPECT_EQ(top->miss, 0);

    EXPECT_EQ(top->we, 1);
    EXPECT_EQ(top->branch_taken, 1);
    EXPECT_EQ(top->branch_instr_addr, pc_ex);
    EXPECT_EQ(top->fsm, fsm);
    EXPECT_EQ(top->branch_type, Vdut_fred_types::BRANCH_BR);
    EXPECT_EQ(top->bpu_branch_target, pc_plus_imm_ex);
}

TEST_F(JumpboxTestbench, Jumpbox2_EXHitNotTaken_IDNothing) {
    int pc_id = 28;
    int pc_ex = 24;
    int res_ex = 17;  // BNE, say
    int pc_plus_four_ex = 28;
    int pc_plus_imm_ex = 36;
    int pc_plus_imm_id = 14;

    int branch_id = Vdut_fred_types::BRANCH_NONE;
    int branch_ex = Vdut_fred_types::BRANCH_BR;
    int branch_taken_ex = 0;

    int fsm = 1;

    RUN(pc_id, pc_ex, res_ex, pc_plus_four_ex, pc_plus_imm_ex, pc_plus_imm_id,
        branch_id, branch_ex, branch_taken_ex, fsm);

    EXPECT_EQ(top->num_flush_cycles, 0);
    EXPECT_EQ(top->miss, 0);

    EXPECT_EQ(top->we, 1);
    EXPECT_EQ(top->branch_taken, 0);
    EXPECT_EQ(top->branch_instr_addr, pc_ex);
    EXPECT_EQ(top->fsm, fsm);
    EXPECT_EQ(top->branch_type, Vdut_fred_types::BRANCH_BR);
    EXPECT_EQ(top->bpu_branch_target, pc_plus_four_ex);
}

TEST_F(JumpboxTestbench, Jumpbox3_EXHitTaken_IDJal) {
    int pc_id = 124;
    int pc_ex = 84;
    int res_ex = 0;
    int pc_plus_four_ex = 88;
    int pc_plus_imm_ex = 124;
    int pc_plus_imm_id = 32;

    int branch_id = Vdut_fred_types::BRANCH_JAL;
    int branch_ex = Vdut_fred_types::BRANCH_BR;
    int branch_taken_ex = 1;

    int fsm = 1;

    RUN(pc_id, pc_ex, res_ex, pc_plus_four_ex, pc_plus_imm_ex, pc_plus_imm_id,
        branch_id, branch_ex, branch_taken_ex, fsm);

    EXPECT_EQ(top->num_flush_cycles, 0);
    EXPECT_EQ(top->miss, 1);
    EXPECT_EQ(top->branch_target, pc_plus_imm_id);

    EXPECT_EQ(top->we, 1);
    EXPECT_EQ(top->branch_taken, 1);
    EXPECT_EQ(top->branch_instr_addr, pc_ex);
    EXPECT_EQ(top->fsm, fsm);
    EXPECT_EQ(top->branch_type, Vdut_fred_types::BRANCH_BR);
    EXPECT_EQ(top->bpu_branch_target, pc_plus_imm_ex);
}

TEST_F(JumpboxTestbench, Jumpbox4_EXHitNotTaken_IDJal) {
    int pc_id = 88;
    int pc_ex = 84;
    int res_ex = 0;
    int pc_plus_four_ex = 88;
    int pc_plus_imm_ex = 84;
    int pc_plus_imm_id = 32;

    int branch_id = Vdut_fred_types::BRANCH_JAL;
    int branch_ex = Vdut_fred_types::BRANCH_BR;
    int branch_taken_ex = 0;

    int fsm = 1;

    RUN(pc_id, pc_ex, res_ex, pc_plus_four_ex, pc_plus_imm_ex, pc_plus_imm_id,
        branch_id, branch_ex, branch_taken_ex, fsm);

    EXPECT_EQ(top->num_flush_cycles, 0);
    EXPECT_EQ(top->miss, 1);
    EXPECT_EQ(top->branch_target, pc_plus_imm_id);

    EXPECT_EQ(top->we, 1);
    EXPECT_EQ(top->branch_taken, 0);
    EXPECT_EQ(top->branch_instr_addr, pc_ex);
    EXPECT_EQ(top->fsm, fsm);
    EXPECT_EQ(top->branch_type, Vdut_fred_types::BRANCH_BR);
    EXPECT_EQ(top->bpu_branch_target, pc_plus_four_ex);
}

TEST_F(JumpboxTestbench, Jumpbox5_EXMissTaken_IDNothing) {
    // Not taken predicted
    // Actually gets taken

    int pc_id = 88;
    int pc_ex = 84;
    int res_ex = 240;
    int pc_plus_four_ex = 88;
    int pc_plus_imm_ex = 140;
    int pc_plus_imm_id = 32;

    int branch_id = Vdut_fred_types::BRANCH_NONE;
    int branch_ex = Vdut_fred_types::BRANCH_JALR;
    int branch_taken_ex = 1;

    int fsm = 3;

    RUN(pc_id, pc_ex, res_ex, pc_plus_four_ex, pc_plus_imm_ex, pc_plus_imm_id,
        branch_id, branch_ex, branch_taken_ex, fsm);

    EXPECT_EQ(top->num_flush_cycles, 1);
    EXPECT_EQ(top->miss, 1);
    EXPECT_EQ(top->branch_target, res_ex);

    EXPECT_EQ(top->we, 1);
    EXPECT_EQ(top->branch_taken, 1);
    EXPECT_EQ(top->branch_instr_addr, pc_ex);
    EXPECT_EQ(top->fsm, fsm);
    EXPECT_EQ(top->branch_type, Vdut_fred_types::BRANCH_JALR);
    EXPECT_EQ(top->bpu_branch_target, res_ex);
}

TEST_F(JumpboxTestbench, Jumpbox6_EXMissNotTaken_IDNothing) {
    // Taken predicted
    // Actually doesn't get taken

    int pc_id = 128;
    int pc_ex = 84;
    int res_ex = 128;
    int pc_plus_four_ex = 88;
    int pc_plus_imm_ex = 160;
    int pc_plus_imm_id = 32;

    int branch_id = Vdut_fred_types::BRANCH_NONE;
    int branch_ex = Vdut_fred_types::BRANCH_BR;
    int branch_taken_ex = 0;

    int fsm = 1;

    RUN(pc_id, pc_ex, res_ex, pc_plus_four_ex, pc_plus_imm_ex, pc_plus_imm_id,
        branch_id, branch_ex, branch_taken_ex, fsm);

    EXPECT_EQ(top->num_flush_cycles, 1);
    EXPECT_EQ(top->miss, 1);
    EXPECT_EQ(top->branch_target, pc_plus_four_ex);

    EXPECT_EQ(top->we, 1);
    EXPECT_EQ(top->branch_taken, 0);
    EXPECT_EQ(top->branch_instr_addr, pc_ex);
    EXPECT_EQ(top->fsm, fsm);
    EXPECT_EQ(top->branch_type, Vdut_fred_types::BRANCH_BR);
    EXPECT_EQ(top->bpu_branch_target, pc_plus_four_ex);
}

TEST_F(JumpboxTestbench, Jumpbox7_EXMissTaken_IDJal) {
    int pc_id = 88;
    int pc_ex = 84;
    int res_ex = 0;
    int pc_plus_four_ex = 88;
    int pc_plus_imm_ex = 240;
    int pc_plus_imm_id = 32;

    int branch_id = Vdut_fred_types::BRANCH_JAL;
    int branch_ex = Vdut_fred_types::BRANCH_BR;
    int branch_taken_ex = 1;

    int fsm = 1;

    RUN(pc_id, pc_ex, res_ex, pc_plus_four_ex, pc_plus_imm_ex, pc_plus_imm_id,
        branch_id, branch_ex, branch_taken_ex, fsm);

    EXPECT_EQ(top->num_flush_cycles, 1);
    EXPECT_EQ(top->miss, 1);
    EXPECT_EQ(top->branch_target, pc_plus_imm_ex);

    EXPECT_EQ(top->we, 1);
    EXPECT_EQ(top->branch_taken, 1);
    EXPECT_EQ(top->branch_instr_addr, pc_ex);
    EXPECT_EQ(top->fsm, fsm);
    EXPECT_EQ(top->branch_type, Vdut_fred_types::BRANCH_BR);
    EXPECT_EQ(top->bpu_branch_target, pc_plus_imm_ex);
}

TEST_F(JumpboxTestbench, Jumpbox8_EXMissNotTaken_IDJal) {
    int pc_id = 240;
    int pc_ex = 84;
    int res_ex = 128;
    int pc_plus_four_ex = 88;
    int pc_plus_imm_ex = 240;
    int pc_plus_imm_id = 32;

    int branch_id = Vdut_fred_types::BRANCH_JAL;
    int branch_ex = Vdut_fred_types::BRANCH_BR;
    int branch_taken_ex = 0;

    int fsm = 1;

    RUN(pc_id, pc_ex, res_ex, pc_plus_four_ex, pc_plus_imm_ex, pc_plus_imm_id,
        branch_id, branch_ex, branch_taken_ex, fsm);

    EXPECT_EQ(top->num_flush_cycles, 1);
    EXPECT_EQ(top->miss, 1);
    EXPECT_EQ(top->branch_target, pc_plus_four_ex);

    EXPECT_EQ(top->we, 1);
    EXPECT_EQ(top->branch_taken, 0);
    EXPECT_EQ(top->branch_instr_addr, pc_ex);
    EXPECT_EQ(top->fsm, fsm);
    EXPECT_EQ(top->branch_type, Vdut_fred_types::BRANCH_BR);
    EXPECT_EQ(top->bpu_branch_target, pc_plus_four_ex);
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
