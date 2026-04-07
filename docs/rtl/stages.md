# Pipelining

For FRED v2, we implemented a simple 5-stage pipeline (IF/ID/EX/MEM/WB), as is very common for RISC cores.

Pipelining is a type of instruction-level parallelism (ILP), which allows multiple instructions to be processed concurrently. However, our design is still single-issue, meaning only one instruction can enter each stage, and only one instruction can retire per clock cycle. Nonetheless, this still provides a great increase in performance due to the reduced critical path, allowing a faster clock speed.

Pipelining also introduces various types of hazards, which must be dealt with. See [control/hazard_unit](control/hazard_unit.md).

## `pipe_reg` and generics in SystemVerilog

Pipeline registers hold intermediate values between stages. Due to potential hazards, they must also support stalling (`~en`) and flushing (`clr`).

Without generics, each stage transition would require its own specialised register. Luckily SystemVerilog supports generics through parameterisation of modules, classes, interfaces, etc. In fact, we already make extensive use of parameters to achieve a modular design and facilitate easier future support for architectural changes like XLEN > 32.

A slightly more complex scenario arises when we wish to use arbitrary struct types for our pipeline registers. Luckily, SystemVerilog allows fully generic typing using type parameters, similar to C++ templates. The only limitation is a lack of constraints, [as in C++20](https://en.cppreference.com/w/cpp/language/constraints.html) or other languages which implement generics.

Note: while other OOP constructs like classes can also use type parameters, many of these features are not synthesisable, nor supported by most toolchains. In contrast, type parameters on modules are generally synthesisable.

Here is our generic pipeline register [`pipe_reg.sv`](/rtl/pipe_reg.sv):

```sv
module pipe_reg #(
    parameter type T = logic,
    parameter T CLR_VAL = '0
) (
    input logic clk,
    input logic en,
    input logic clr,
    input T din,
    output T dout
);
  always_ff @(posedge clk) begin
    if (clr) dout <= CLR_VAL;
    else if (en) dout <= din;
  end
endmodule
```

This module can then be instantiated multiple times, with arbitrary types, as shown in a simplified example below.

```sv
  typedef struct packed {/* ... */} pipe1_t;

  pipe1_t     din1, dout2;  // we can use structs
  logic [2:0] din2, dout2;  // ..or any other type

  pipe_reg #(
      .T(pipe1_t)
  ) if_id_reg (
    .din(din1),
    .dout(dout1),
    .*  // shorthand for implicit connections
  );

  /* (combinational stage logic) */

  pipe_reg #(
      .T(logic [2:0])
  ) id_ex_reg (
    .din(din2),
    .dout(dout2),
    .*
  );
```

For how we actually use `pipe_reg`, see [`rtl/fred.sv`](/rtl/fred.sv).

## FRED v3 and future iterations

Currently the branch unit introduces a relatively long critical path from output of the IF/ID register, to input of instruction memory read address. To reduce this, we plan to put an additional register at the input of the instruction memory (or rather instruction cache, once we switch to a modified-Harvard model). This would effectively split the IF stage into two: _Program Counter gen_ (commonly PC or PCG), and an _Instruction Fetch_ (IF) stage.
