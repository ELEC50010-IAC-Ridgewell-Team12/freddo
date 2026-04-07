# Immediate decoder

This is handled by the module [`imm_dec`](/rtl/control/imm_dec.sv). We decided against a dedicated 'extend' flag from the CU as done in some other designs, and instead put all logic related to sign-extension with the immediate decoder module. This module is effectively a single switch-case statement on the opcode of the instruction.
