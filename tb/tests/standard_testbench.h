/**
 * This file adapted from the provided tb/tests/base_testbench.h from
 * Lab 4
 */

#ifndef STANDARD_TESTBENCH_H
#define STANDARD_TESTBENCH_H

#include <memory>

// header for model of device under test
#include "Vdut.h"
#include "gtest/gtest.h"
#include "verilated.h"
#include "verilated_vcd_c.h"

#define MAX_SIM_CYCLES 10000

extern unsigned int ticks;

class StandardTestbench : public testing::Test {
   public:
    // run before a test is run
    void SetUp() override {
        top = std::make_unique<Vdut>();
        tfp = std::make_unique<VerilatedVcdC>();

        initialiseInputs();
    }

    // run after a test is run
    void TearDown() override {
        top->final();
        tfp->close();
    }

    virtual void initialiseInputs() = 0;

   protected:
    std::unique_ptr<Vdut> top;
    std::unique_ptr<VerilatedVcdC> tfp;
};

#endif
