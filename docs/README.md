# FRED Documentation

For documentation of the design, see [docs/rtl/](rtl/), and for simulation/verification see [docs/tb/](tb/tb.md).

## History

This is an incomplete history, but has been kept (slightly modified) from the original coursework. It references prior module content and labs that are not made public, but is kept regardless for completeness and anyone's interest.

<details>
<summary>Expand history</summary>

### FRED v1 (single-cycle)

Our primary objective for FRED v1 was to produce a single RISC-V hart that could execute every instruction (bar `fence`, CSR instructions etc.). This required that we build a basic microarchitecture. For the sake of simplicity, we decided to start with the work we did for Lab 4 (FREYA) and add features until we could run basic programs. In order to do this, we expanded the enums we used for inter-module communication. We also added parameterisation to many of our modules and defined interfaces in many instances so that work was reusable, expandable, and would meet the specifications of all other components.

We also had to write unit tests for each module as well as the CPU as a whole. Our toolchain for this was also based on the labs, in that we used Verilator (although a newer version than that used in lab 0), and GTest. There were initially some concerns over compatibility between Verilator and certain features of SystemVerilog - primarily, getting it to consistently export custom types/enums/structs/interfaces to the C++ model proved to be quite hard. This issue was resolved through the introduction of testbench-specific top-level modules (which can be found in `tb/tests/sv`), used to split packed signals out into standard logic inputs/outputs.

To make our test systems work, we modified `doit.sh` to use a more modular approach to allow for better scalability.

As an expansion to FRED v1, there were two different attempts to port the CPU to an FPGA. One, by @alex-ha-192, was an attempt to port FRED to a MAX10-based board using Quartus. Despite some efforts to get Quartus to compile FRED correctly, this attempt failed. A more successful attempt was @Weissnix4711's attempt to use yosys to port FRED to an ECP5-based FPGA board.

### FRED v2 (pipelined, with forwarding and branch prediction)

The next obvious stage for FRED was to speed things up by adding pipelining. We decided to follow the project brief and do hazard handling properly by forwarding values from further pipeline stages instead of inserting NOPs.

To simplify the top module, we have used [our microarchitecture](plots/fred2_1_uarch.png) to build a separate module for each stage, then used a fully genericised pipeline register between each stage. By passing the values and associated register numbers to a dedicated hazard unit, and MUXing inputs to components like the ALU and register files, we can implement forwarding. ~~Further details on each component are available in their own dedicated `.md` file.~~

We felt that it would be a natural extension of a pipelined CPU to add a primitive branch predictor. We already need to resolve branches when accounting for pipelines (stalling when necessary etc.), and a branch predictor would not add significantly to this. ~~The branch predictor added around a day and a half to our debugging.~~ Details on the implementation of this can be found in [`bpu.md`](/docs/rtl/control/bpu.md).

### FRED 3 (adding cache, von Neumann memory, and CSRs)

We plan, if time allows, to add two levels of cache (separate instruction and data caches using, likely, a form of direct addressing, and a set-associative L2 cache). There are branches in the repository that show some basic work on this.

We also want to unify our Harvard memory architecture into a von Neumann architecture to better reflect how real-world systems operate. This entails having to handle self-modifying code, but our control systems have been designed with sufficiently robust logic with this in mind.

As well as this, we want to add support for CSRs.

</details>
