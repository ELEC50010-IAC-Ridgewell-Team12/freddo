# Testbenches

Our tests are written with gtest and then combined with SystemVerilog files through Verilator to generate an executable that runs all the tests. The results of each test are saved and then compiled into a final success/fail result at the end.

As well as testing the overall system, we include behavioural tests for all individual components that make up FRED.

The testbench was written in this way for purposes of coursework submission and this process may be changed in future. Please note that the testbench documentation has been shortened significantly from the non-public coursework project and may be missing some details.
