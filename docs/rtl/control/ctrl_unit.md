# Control unit

## Control Unit signals and the `ctrl_if` interface

All control signals to and from the CU are in a systemverilog interface `ctrl_if`.

Please see [docs/rtl/common](common.md) for justification behind this, and [`ctrl_if.sv`](/rtl/common/ctrl_if.sv) for all the signals used by the CU.

### Resolving conditional branch

Fred v1 uses arm-style (NZCV) flags, though we plan to move away from this in the second iteration. See [datapth.md](datapath.md) for more details on how our ALU implements the flags.

All control transfer instructions are handled by the `get_pc_src` function in the CU, see below. Please note how branch instructions (opcode `7'b1100011`) rely on the `func3` bits of the instruction word, to decode the exact type of branch. See also the [ARM7 ISA manual](https://iitd-plos.github.io/col718/ref/arm-instructionset.pdf#page=5) for a useful summary of arm condition flags.

```sv
function automatic pc_src_e get_pc_src(opc_e opc, logic [2:0] f3);
  unique case (opc)
    // Conditional branches
    OPC_BRANCH: begin
      logic br_ok;
      unique case (f3)
        F3_BEQ:  br_ok = ctrl.flags.z;
        F3_BNE:  br_ok = !ctrl.flags.z;
        F3_BLT:  br_ok = (ctrl.flags.n ^ ctrl.flags.v);
        F3_BGE:  br_ok = !(ctrl.flags.n ^ ctrl.flags.v);
        F3_BLTU: br_ok = !ctrl.flags.c;
        F3_BGEU: br_ok = ctrl.flags.c;
        default: br_ok = 0;  // Invalid branch instruction
      endcase
      return br_ok ? PC_JUMP_REL : PC_NO_JUMP;
    end

    // Jumps
    OPC_JAL:  return PC_JUMP_REL;
    OPC_JALR: return PC_JUMP_ABS;

    // Regular instructions
    OPC_LOAD, OPC_OP_IMM, OPC_AUIPC, OPC_STORE, OPC_OP, OPC_LUI: return PC_NO_JUMP;
    default: return PC_NO_JUMP;
  endcase
endfunction
```
