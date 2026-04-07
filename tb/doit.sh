#!/bin/bash

# Provided as part of the project brief, slightly modified for RTL file subfolder
# support and to provide less verbose output.

# Any at symbols (@) in file names will be replaced with forward slashes when passed
# to verilator, allowing SystemVerilog files in subfolders to be targeted through
# the use of an at symbol in a testbench's name.

# This script runs the testbench
# Usage: ./doit.sh <file1.cpp> <file2.cpp>

# Constants
SCRIPT_DIR=$(dirname "$(realpath "$0")")
TEST_FOLDER=$(realpath "$SCRIPT_DIR/tests")
RTL_FOLDER=$(realpath "$SCRIPT_DIR/../rtl")
GREEN=$(tput setaf 2)
RED=$(tput setaf 1)
CYAN=$(tput setaf 6)
RESET=$(tput sgr0)

# Variables
passes=0
fails=0


# Handle terminal arguments
if [[ $# -eq 0 ]]; then
    # If no arguments provided, run all tests
    files=(${TEST_FOLDER}/*.cpp)
else
    # If arguments provided, use them as input files
    files=("$@")
fi

# various required files
cd $RTL_FOLDER
class_files=$(find $PWD -type f -name "*_c.sv")
if_files=$(find $PWD -type f -name "*_if.sv")

cd $SCRIPT_DIR

# Wipe previous test output
rm -rf test_out/*
rm data.hex
rm program.hex
rm waveform.vcd

# Iterate through files
for file in "${files[@]}"; do
    name=$(basename "$file" _tb.cpp | cut -f1 -d\- | tr @ /)

    # If verify.cpp -> we are testing the top module
    if [ $name == "verify.cpp" ]; then
        name="fred" # top.sv is called fred.sv in this repo
    fi

    printf "\n${CYAN}For $name.sv:\n${RESET}"

    top_basename=$(basename $name)
    top_sv=$(find $TEST_FOLDER/sv -name "${top_basename}_tb.sv")
    top_stuff=""
    extra_top_stuff="--top ${top_basename}"
    if [ ! -z "$top_sv" -a "$top_sv" != " " ]; then
        top_stuff="${top_sv}"
        extra_top_stuff="--top ${top_basename}_tb"
    fi

    printf "Running verilator...\n"
    # Translate Verilog -> C++ including testbench
    verilator   -Wall --trace \
                -cc \
                ${RTL_FOLDER}/common/types/{isa,fred}_types.sv \
                ${RTL_FOLDER}/common/types/ctrl_types.sv \
                ${class_files} \
                ${if_files} \
                ${RTL_FOLDER}/control/*.sv \
                ${RTL_FOLDER}/datapath/*.sv \
                ${RTL_FOLDER}/memory/*.sv \
                ${RTL_FOLDER}/stages/*.sv \
                ${RTL_FOLDER}/*.sv \
                ${top_stuff} \
                ${extra_top_stuff} \
                --exe ${file} \
                -y ${RTL_FOLDER}/common/ \
                --prefix "Vdut" \
                -o Vdut \
                -LDFLAGS "-lgtest -lgtest_main -lpthread"

    printf "Building C++ project...\n"
    # Build C++ project with automatically generated Makefile
    make -s -j -C obj_dir/ -f Vdut.mk

    printf "Running tests...\n"
    # Run executable simulation file
    ./obj_dir/Vdut

    # Check if the test succeeded or not
    if [ $? -eq 0 ]; then
        ((passes++))
    else
        ((fails++))
    fi

    # read -p "Press enter to continue..."

done

# Save obj_dir in test_out
mv obj_dir test_out/

testSuitesSuffix=""
total=$((passes + fails))
if [ $total -ne 1 ]; then
    testSuitesSuffix="s"
fi

printf "\n\n${CYAN}RESULTS:\n${RESET}"

if [ $fails -eq 0 ]; then
    echo "${GREEN}Success! All ${passes} test suite${testSuitesSuffix} passed!${RESET}"
    exit 0
else 
    echo "${RED}Failure! Only ${passes} test suite${testSuitesSuffix} passed out of ${total}.${RESET}"
    exit 1
fi
