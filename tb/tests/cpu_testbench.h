#pragma once

#include <utility>

#include "Vdut.h"
#include "gtest/gtest.h"
#include "verilated.h"
#include "verilated_vcd_c.h"

#define MAX_SIM_CYCLES 10000

class CpuTestbench : public ::testing::Test {
   public:
    void SetUp() override {
        // Create new context for simulation
        context_ = new VerilatedContext;
        ticks_ = 0;
    }

    void setupTest(const std::string& name) {
        name_ = name;
        // Assemble the program
        std::ignore = system(("./assemble.sh asm/" + name_ + ".s").c_str());
        // Create default empty file for data memory
        std::ignore = system("touch data.hex");
    }

    void setDataPosition(unsigned int position) {
        const std::string dataFile = "data.hex";
        const unsigned int max = 0x8000;
        position <<= 1;

        for (int k = 0; k < position / max; k++) {
            std::string toAdd = "";
            // add leading 0x00s
            unsigned int blockSize =
                ((k * max) + max < position) ? max : position - k * max;

            for (unsigned int i = 0; i < blockSize; i++) {
                toAdd += "0";

                if (i % 8 == 7) toAdd += " ";

                // FIX: compare against the end of this block, not the entire
                // position
                if ((i + 1) % 32 == 0 && i != blockSize - 1) toAdd += "\n";
            }

            std::ignore = system(("echo \"" + toAdd + "\" | cat - " + dataFile +
                                  " > tempData && mv tempData " + dataFile)
                                     .c_str());
        }
    }

    // CPU instantiated outside of SetUp to allow for correct
    // program to be assembled and loaded into instruction memory
    void initSimulation() {
        top_ = new Vdut(context_);
        tfp_ = new VerilatedVcdC;

        // Initialise trace and simulation
        Verilated::traceEverOn(true);
        top_->trace(tfp_, 99);
        tfp_->open(("test_out/" + name_ + "/waveform.vcd").c_str());

        // Initialise inputs
        top_->clk = 1;
        top_->rst = 1;
        // top_->trigger = 0;      // as of yet unused
        runSimulation(10);  // Process reset
        top_->rst = 0;
    }

    // Runs the simulation for a clock cycle, evaluates the DUT, dumps waveform.
    void runSimulation(int cycles = 1) {
        for (int i = 0; i < cycles; i++) {
            for (int clk = 0; clk < 2; clk++) {
                top_->eval();
                tfp_->dump(2 * ticks_ + clk);
                top_->clk = !top_->clk;
            }
            ticks_++;

            if (Verilated::gotFinish()) {
                exit(0);
            }
        }
    }

    void TearDown() override {
        // End trace and simulation
        top_->final();
        tfp_->close();

        // Free memory
        if (top_) delete top_;
        if (tfp_) delete tfp_;
        delete context_;

        // Save data and program memory files to test_out directory
        std::ignore =
            system(("mv data.hex test_out/" + name_ + "/data.hex").c_str());
        std::ignore = system(
            ("mv program.hex test_out/" + name_ + "/program.hex").c_str());
    }

    void setDataB(const std::string& data_file) {
        // Fill data.hex with program data
        const std::string cmd = R"(
            awk '{for(i=1;i<=NF;i++){printf "%02s", $i}}' )" +
                                    data_file + R"( \
            | tr ' ' '0' \
            | xxd -r -p \
            | xxd -p -c4 \
            | sed 's/^\(..\)\(..\)\(..\)\(..\)$/\4\3\2\1/' \
            > data.hex
        )";

        std::ignore = system(cmd.c_str());
    }

   protected:
    VerilatedContext* context_;
    Vdut* top_;
    VerilatedVcdC* tfp_;
    std::string name_;
    unsigned int ticks_;
};
