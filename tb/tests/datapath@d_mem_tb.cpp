/**
 * Verifies behaviour of data memory, exits with 0 on success.
 */

#include "Vdut_fred_types.h"
#include "standard_testbench.h"

// defined as a macro because TEST_F doesn't like external functions that much
#define RW(_val, _addr, _size, _signExt) \
    top->clk = 0;                        \
    top->size = _size;                   \
    top->we = 1;                         \
    top->sign_ext = _signExt;            \
    top->addr = _addr;                   \
    top->din = _val;                     \
    top->eval();                         \
    top->clk = 1;                        \
    top->eval();                         \
    top->clk = 0;                        \
    top->eval();                         \
    top->clk = 1;                        \
    top->eval();                         \
    top->clk = 0;                        \
    top->eval();                         \

Vdut* top;
VerilatedVcdC* tfp;

void writeToAddr(std::unique_ptr<Vdut>& ptr, int addr, int val,
                 Vdut_fred_types::d_mem_rw_size_e size) {}

class DMemTestbench : public StandardTestbench {
   protected:
    void initialiseInputs() override {
        top->clk = 0;
        top->size = Vdut_fred_types::D_MEM_WORD;
        top->we = 0;
        top->addr = 0;
        top->din = 0;
    }
};

TEST_F(DMemTestbench, DMem0_ReadWriteAlignedWord) {
    int val = 0x1234ABCD;

    RW(val, 0x18, Vdut_fred_types::D_MEM_WORD, 0)

    EXPECT_EQ(top->dout, val);
}

TEST_F(DMemTestbench, DMem1_ReadWriteUnalignedWord) {
    int val = 0x1234ABCD;

    RW(val, 0x19, Vdut_fred_types::D_MEM_WORD, 0)

    // Data crossing a word boundary cannot be written in one cycle.
    // This should instead cause an exception.
    EXPECT_NE(top->dout, val);
}

TEST_F(DMemTestbench, DMem2_ReadWriteUnsignedAlignedHalf) {
    int val = 0x1234FBCD;

    RW(val, 0x04, Vdut_fred_types::D_MEM_HALF, 0)

    EXPECT_EQ(top->dout, val & 0xFFFF);
}

TEST_F(DMemTestbench, DMem3_ReadWriteUnsignedUnalignedHalf) {
    int val = 0x1234FBCD;

    RW(val, 0x05, Vdut_fred_types::D_MEM_HALF, 0)

    EXPECT_EQ(top->dout, val & 0xFFFF);
}

TEST_F(DMemTestbench, DMem4_ReadWriteSignedAlignedHalf) {
    int val = 0x1234FBCD;

    RW(val, 0x08, Vdut_fred_types::D_MEM_HALF, 1)

    EXPECT_EQ(top->dout, 0xFFFF0000 + (0xFFFF & val));
}

TEST_F(DMemTestbench, DMem5_ReadWriteSignedUnalignedHalf) {
    int val = 0x1234FBCD;

    RW(val, 0x09, Vdut_fred_types::D_MEM_HALF, 1)

    EXPECT_EQ(top->dout, 0xFFFF0000 + (0xFFFF & val));
}

TEST_F(DMemTestbench, DMem6_ReadWriteUnsignedAlignedByte) {
    int val = 0x1234FB8D;

    RW(val, 0x04, Vdut_fred_types::D_MEM_BYTE, 0)

    EXPECT_EQ(top->dout, val & 0xFF);
}

TEST_F(DMemTestbench, DMem7_ReadWriteUnsignedUnalignedByte) {
    int val = 0x1234FB8D;

    RW(val, 0x05, Vdut_fred_types::D_MEM_BYTE, 0)

    EXPECT_EQ(top->dout, val & 0xFF);
}

TEST_F(DMemTestbench, DMem8_ReadWriteSignedAlignedByte) {
    int val = 0x1234FB8D;

    RW(val, 0x08, Vdut_fred_types::D_MEM_BYTE, 1)

    EXPECT_EQ(top->dout, 0xFFFFFF00 + (0xFF & val));
}

TEST_F(DMemTestbench, DMem9_ReadWriteSignedUnalignedByte) {
    int val = 0x1234FB8D;

    RW(val, 0x09, Vdut_fred_types::D_MEM_BYTE, 1)

    EXPECT_EQ(top->dout, 0xFFFFFF00 + (0xFF & val));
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
