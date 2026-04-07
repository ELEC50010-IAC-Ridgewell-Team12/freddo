# Control path documentation

## FRED v1

<details>
<summary>Historical details kept only for completeness</summary>

The control path for FRED v1 was relatively simple. Please see the [uarch diagram](/docs/plots/fred1_uarch.png). We essentially just ferry signals from where branches are generated to the PC.

</details>

## Adaptations for FRED v2

We now pass PC+4 and PC+imm through pipeline stages because it makes branch unit calculations easier and simplifies design, even if it does use more registers.

### haz_if and branch_if

- Safety, through use of modports, an advantage not previously discussed for fred1

 The four flags are unnecessary as rv32i only specifies beq/blt/bltu (and inverses of). Additionally, it had already confused us before. Therefore, we instead chose to use three flags directly related to each of these conditional branches: EQ/LT/LTU.

### FRED v2

The main other inclusion made to the FRED v2 control path was to add pipelining and branch prediction, but these are discussed in more detail in other files.
