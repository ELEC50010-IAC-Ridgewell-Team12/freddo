# Control path testbench(es)

The testbench files used to test the control section of FRED can all be found in `tb/tests` - all files starting with `control@` test a different control element of the system.

## Immediate Decoder

The immediate decoder is a single module to extract and sign extend the immediate value from a given instruction. As such, it takes the entire instruction as input, and outputs the immediate within the instruction depending on its type (I, U, R, J, B).

## Control Unit

The control unit testbench feeds every type of supported instruction to the module and checks for correct outputs. As `ctrl_unit.sv` makes use of both an interface and structs in its input/output, a second SystemVerilog file found in `tb/tests/sv/control/ctrl_unit_tb.sv` is used as the top module to seperate all the signals contained in the interface/structs into their own inputs/outputs. This module is automatically included when running the testbench through `make` or `doit.sh`.

## FRED v2

We have added testbenches for the new jumpbox, hazard unit, and BPU. For details on those, see the testbench files.
