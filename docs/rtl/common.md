# `rtl/common/`

## A (rather long) note about SystemVerilog interfaces, structs, and parameterisation

For readability and maintainability, it is generally good practice to bundle a large number of related signals together under a single name, rather than defining modules with many individual ports. There are several ways to achieve this, but we settled on using interfaces.

### Interfaces

We elected to use interfaces, a fairly new construct in SystemVerilog, for the control unit and alu in FRED v1. Interfaces allow related signals to be grouped together under a single port name, improving clarity and reducing the amount of boilerplate necessary, as the signals do not need to be defined individually in `top.sv` or wherever the modules are instantiated. It would also allow modules to share a common interface or allow easier code-reuse, but FRED v1 does not make use of this feature.

### Why we don't use other approaches

There are, of course, other means to achieve the same ends. For example, we could define our own structs and use those types for module ports. However, that approach has some disadvantages:

- Struct ports are unidirectional: i.e. a module would require separate structs for input and output signals.
- Structs cannot easily be parameterised.

Parameterising struct typedefs, or the package they are defined in, is illegal in SystemVerilog (as the struct/package is never instantiated like an interface is).

One could also use preprocessor directives (like `` `define ``) to overcome this, but this is also generally discouraged in 'modern' SystemVerilog due to the loss of typing, namespace control and general issues with debugging macro-heavy code.

```sv
package my_pkg /* #(parameter int XLEN = 32) ILLEGAL */;
  typedef struct packed /* #(parameter int XLEN = 32) ILLEGAL */ {
    logic [XLEN-1:0] a; // cannot use XLEN here
  } my_t;
endpackage


// Aside: XLEN is standard RISC-V terminology for native word size, not a term we came up with
interface my_if #(parameter int XLEN = 32); // LEGAL
  logic [XLEN-1:0] a, b; // LEGAL
  modport my_mp(input a, output b); // directionality
endinterface
```

Another alternative is to define structs inside parameterised classes, as shown below. This does technically allow for parameterisable struct fields. However, it does not provide directionality, and actually presents some more challenges as many toolchains only partially support this use case. Additionally, this seemed less idiomatic, and was, we found, harder to read.

```sv
class my_c #(parameter int RLEN = 5);
  typedef struct packed {
    logic [RLEN-1:0] reg_addr;
    /* ... */
  } my_t;
endclass

module my_mod #(
  parameter int XLEN = 64,
  localparam int RLEN = $clog2(XLEN)
) (
  my_c#(RLEN)::my_t out
);
  assign out.reg_addr = /* ... */;
endmodule
```

### When we use interfaces (and when we don't)

We use interfaces for the control unit and the ALU, where bundling together many signals greatly improves code clarity (especially so for the CU). However, not every module benefits from an interface. For smaller modules with few ports, interfaces may obscure rather than clarify.

In some areas we do actually also use structs by themselves. For example, we define `d_mem_t` and use it in the control unit interface, [`ctrl_if.sv`](/rtl/common/ctrl_if.sv) and the data memory module, [`d_mem.sv`](/rtl/datapath/d_mem.sv).

This struct holds useful control signals for the data memory, like a write enable, the size of the data to be retrieved (word/half/byte), and whether to sign extend (i.e. `LH`, `LB` instructions) or not (i.e. `LHU`, `LBU`). It is, however, important to note that nothing in `d_mem_t` would actually benefit from being parameterised (as it is essentially fixed by the ISA - we do not plan on implementing RV64I), nor are there any output signals. Hence, we do not bother with an interface.

```sv
typedef enum logic [1:0] {
  D_MEM_WORD = 2'b00,
  D_MEM_HALF = 2'b01,
  D_MEM_BYTE = 2'b10
} d_mem_rw_size_e;

typedef struct packed {
  d_mem_rw_size_e size;
  logic we, sign_ext;
} d_mem_t;

module d_mem #(
  parameter int XLEN = 32
) (
  input logic clk,
  input d_mem_t data_ctrl,
  input logic [XLEN-1:0] addr, // Address and data ports are parameterised
  input logic [XLEN-1:0] din,
  output logic [XLEN-1:0] dout
);
```

## Structure

The `rtl/common/` directory contains three files: [`alu_if.sv`](/rtl/common/iface/alu_if.sv) (ALU interface), `ctrl_if.sv` (CU interface), and [`isa_types.sv`](/rtl/common/types/isa_types.sv).

Because of the number of individual signals, `ctrl_if` contains some further documentation, though everything should be more or less self-explanatory.

### [`isa_types.sv`](/rtl/common/isa_types.sv)

All structs and enums defined by us which do not require parameterisation can be found in the `isa_types` package. Please note that, despite the name, this package contains both items rigidly defined by the ISA (e.g. the `opc_e` enum for possible opcodes), and types which have been developed for our specific uarch and as such have no formal definition in the RISC-V ISA (e.g. `alu_flags_t`).

The name rather refers to the fact that these types are independent of specific variant (RV32E/I, RV64E/I, ...), or are otherwise not worth parameterising. The naming confusion has been cleared up in FRED v2 by splitting our definitions into `isa_types` and `fred_types`.

Where confusion could arise, the [`isa_types.sv`](/rtl/common/isa_types.sv) file contains further comments on usage.

## Verilation

The interfaces contain references to types defined in `isa_types.sv`. It is therefore required to compile `isa_types.sv` before the `*_if.sv` files. If using our test script (`doit.sh`), or our provided makefile, this should be handled.
