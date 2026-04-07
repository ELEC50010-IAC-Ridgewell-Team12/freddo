# ALU

## FRED v1

<details>
<summary>Historical details kept only for completeness</summary>

Our RISC-V single-cycle CPU uses a basic ALU that uses ARM-style flags. These took significant debugging, but we eventually settled on correct logic to trigger each of them (information about ARM flags on the Internet is often conflicting or incorrect) according to the testbench. Notably, we use inverted carry (C), setting C to 0 when we *have* used a carry. Notably, the carry flag must be set differently depending on whether the operation is an `ALU_SUB` or not (the one used for comparisons and, of course, subtraction operations).

In addition to the flags, the ALU implements several commands (bitwise logic, arithmetic, comparisons) to the spec of the RISC-V ISA, using SystemVerilog's built-in syntax (e.g. `+`) wherever possible.

To implement unsigned operations (e.g. SLTU for unsigned comparison), we extend each operand with a 0 bit. For the sake of finding the correct overflow/carry flags, we end up writing each ALU operation into a 33-bit register in any case, so this is not a problem.

The main problem with the ALU is that it uses ARM-style flags, which are more complex to implement, lead to increased time spent debugging, and not really necessary. In future, we will move to a more "RISC-V" set of flags, or rather one `eq` flag and some additional control unit logic.

More general documentation regarding interfaces can be found in [common](../common.md), but here it will suffice to mention that we use an interface to make the ALU easier to integrate with other components. The interface for the ALU is made up of operands and an opcode, while we use an enum to contain all of our flags instead of attempting to use four separate signals and keep them organised.

</details>

## FRED v2

The main change we made to the ALU in FRED v2 was to change the internals from ARM-style flags to a more idiomatic RISC-V way of doing things, i.e. having an equivalence flag and letting [the control unit](../control/ctrl_unit.md) determine whether this leads to a jump.
