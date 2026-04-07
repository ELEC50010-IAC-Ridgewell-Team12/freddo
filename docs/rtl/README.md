# FRED uarch overview

## Index

- [common](common.md): Some of @Weissnix4711's (maybe vaguely interesting?) ramblings and complaints about SystemVerilog. This may help to build an understanding of why certain choices were made in this project.
- [stages](stages.md): An explanation of pipelining for FRED v2 onwards
- [control path](control/)
- [datapath](datapath/)

## v1: Single-cycle

<details>
<summary>Historical details kept only for completeness</summary>

As the initial iteration, the FRED v1 microarchitecture evolved rapidly from our [original plan](/docs/plots/fred1_microarchitecture.pdf), to the design shown below. Since the uarch was expected to change significantly again with the move to a pipelined design for v2, we only produced the following sketch.

![Fred uarch v1](/docs/plots/fred1_uarch.png)

</details>

## v2: 5-stage pipelined

![Fred uarch v2](/docs/plots/fred2_uarch.png)

### v2.1: Corrected hazard handling and BPU tweaks

The main changes from v2 include:

- Muxing the value to be forwarded from the MEM stage
- BPU fsm state is sent through pipeline, preventing issues when writing back a branch resolution. See: [control/bpu](control/bpu.md) for justification.
- Remove unused signals (`pc` entering MEM stage, `pc_if` and `pc_plus_four_id` in `branch_if`). See: [control/jumpbox](control/jumpbox.md).

![Fred uarch v2.1](/docs/plots/fred2_1_uarch.png)
