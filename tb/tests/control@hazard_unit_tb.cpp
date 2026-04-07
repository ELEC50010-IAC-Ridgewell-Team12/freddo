/**
 * Verifies behaviour of PC register, exits with 0 on success.
 */

#include "Vdut_fred_types.h"
#include "standard_testbench.h"

Vdut* top;
VerilatedVcdC* tfp;

#define RUN_RAW(_rs1_ex, _rs2_ex, _rd_mem, rd_mem_we, _rd_wb, _rd_wb_we) \
    top->rs1_ex = _rs1_ex;                                               \
    top->rs2_ex = _rs2_ex;                                               \
    top->rd_mem = _rd_mem;                                               \
    top->rd_mem_we = rd_mem_we;                                          \
    top->rd_wb = _rd_wb;                                                 \
    top->rd_wb_we = _rd_wb_we;                                           \
    top->eval();

#define RUN_LOAD(_reg_src_ex, _rd_ex, _rs1_id, _rs2_id) \
    top->reg_src_ex = _reg_src_ex;                      \
    top->rd_ex = _rd_ex;                                \
    top->rs1_id = _rs1_id;                              \
    top->rs2_id = _rs2_id;                              \
    top->eval();

class HazardUnitTestbench : public StandardTestbench {
   protected:
    void initialiseInputs() override {
        top->rs1_id = 0;
        top->rs2_id = 0;
        top->rs1_ex = 0;
        top->rs2_ex = 0;
        top->rd_ex = 0;
        top->rd_mem = 0;
        top->rd_wb = 0;
        top->reg_src_ex = Vdut_fred_types::REG_SRC_ALU;
        // top-> // ...
    }
};

TEST_F(HazardUnitTestbench, HazardUnit0_RAW_MEM) {
    const int rd_mem_we = 1;
    const int rd_wb_we = 0;
    const int rd_mem = 10;  // a0
    const int rd_wb = 0;
    int rs1_ex = 10;  // a0
    int rs2_ex = 5;   // t0

    RUN_RAW(rs1_ex, rs2_ex, rd_mem, rd_mem_we, rd_wb, rd_wb_we);

    EXPECT_EQ(top->fwd_rs1, Vdut_fred_types::FWD_MEM);
    EXPECT_EQ(top->fwd_rs2, Vdut_fred_types::FWD_NO);

    rs1_ex = 5;
    rs2_ex = 10;

    RUN_RAW(rs1_ex, rs2_ex, rd_mem, rd_mem_we, rd_wb, rd_wb_we);

    EXPECT_EQ(top->fwd_rs1, Vdut_fred_types::FWD_NO);
    EXPECT_EQ(top->fwd_rs2, Vdut_fred_types::FWD_MEM);
}

TEST_F(HazardUnitTestbench, HazardUnit1_RAW_WB) {
    const int rd_mem_we = 0;
    const int rd_wb_we = 1;
    const int rd_mem = 0;
    const int rd_wb = 10;
    int rs1_ex = 10;
    int rs2_ex = 5;

    RUN_RAW(rs1_ex, rs2_ex, rd_mem, rd_mem_we, rd_wb, rd_wb_we);

    EXPECT_EQ(top->fwd_rs1, Vdut_fred_types::FWD_WB);
    EXPECT_EQ(top->fwd_rs2, Vdut_fred_types::FWD_NO);

    rs1_ex = 5;
    rs2_ex = 10;

    RUN_RAW(rs1_ex, rs2_ex, rd_mem, rd_mem_we, rd_wb, rd_wb_we);

    EXPECT_EQ(top->fwd_rs1, Vdut_fred_types::FWD_NO);
    EXPECT_EQ(top->fwd_rs2, Vdut_fred_types::FWD_WB);
}

TEST_F(HazardUnitTestbench, HazardUnit2_RAW_ZERO) {
    const int rd_mem_we = 1;
    const int rd_wb_we = 1;
    int rd_mem = 0;  // x0 should never be forwarded
    int rd_wb = 0;
    int rs1_ex = 0;
    int rs2_ex = 0;

    RUN_RAW(rs1_ex, rs2_ex, rd_mem, rd_mem_we, rd_wb, rd_wb_we);

    EXPECT_EQ(top->fwd_rs1, Vdut_fred_types::FWD_NO);
    EXPECT_EQ(top->fwd_rs1, Vdut_fred_types::FWD_NO);
}

TEST_F(HazardUnitTestbench, HazardUnit3_LoadUse) {
    const int reg_src_ex = Vdut_fred_types::REG_SRC_DMEM;
    const int rd_ex = 10;
    int rs1_id = 6;
    int rs2_id = 10;
    // eg.
    // lw a0 0(t0)
    // add t1 t1 a0

    RUN_LOAD(reg_src_ex, rd_ex, rs1_id, rs2_id);

    EXPECT_EQ(top->stall_if, 1);
    EXPECT_EQ(top->stall_id, 1);
    EXPECT_EQ(top->flush_id, 0);
    EXPECT_EQ(top->flush_ex, 1);

    // ...
    // sub t1 a0 t1
    rs1_id = 10;
    rs2_id = 6;

    RUN_LOAD(reg_src_ex, rd_ex, rs1_id, rs2_id);

    EXPECT_EQ(top->stall_if, 1);
    EXPECT_EQ(top->stall_id, 1);
    EXPECT_EQ(top->flush_id, 0);
    EXPECT_EQ(top->flush_ex, 1);

    // ...
    // add t1 t1 t0
    rs1_id = 6;
    rs2_id = 5;

    RUN_LOAD(reg_src_ex, rd_ex, rs1_id, rs2_id);

    EXPECT_EQ(top->stall_if, 0);
    EXPECT_EQ(top->stall_id, 0);
    EXPECT_EQ(top->flush_id, 0);
    EXPECT_EQ(top->flush_ex, 0);
}

TEST_F(HazardUnitTestbench, HazardUnit4_FlushOneCycle) {
    const int rd_mem_we = 1;
    const int rd_wb_we = 1;
    int rd_mem = 0;  // x0 should never be forwarded
    int rd_wb = 0;
    int rs1_ex = 0;
    int rs2_ex = 0;

    RUN_RAW(rs1_ex, rs2_ex, rd_mem, rd_mem_we, rd_wb, rd_wb_we);

    EXPECT_EQ(top->fwd_rs1, Vdut_fred_types::FWD_NO);
    EXPECT_EQ(top->fwd_rs1, Vdut_fred_types::FWD_NO);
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
