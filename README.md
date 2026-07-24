# FRED (FRED: a RISC-V Educational Design)

Team 12's implementation of the [ELEC50010 assignment](https://github.com/EIE2-IAC-Labs/Project_Brief): a single-hart RISC-V core, written in SystemVerilog.

---

The `main` branch may be a work in progress. Please check [releases](https://github.com/ELEC50010-IAC-Ridgewell-Team12/freddo/releases), or in the sidebar, for finished iterations.

## Release overview

| Revision | spec | Key features of uarch | Simulation verified | FPGA proven (ECP5) |
| --- | --- | --- | --- | --- |
| [**v1**](https://github.com/ELEC50010-IAC-Ridgewell-Team12/fred/releases/tag/v1)* | rv32i | Single cycle, in-order, Harvard | Y | Y |
| _v2 (dropped)_ | rv32i | 5-stage pipeline, von Neumann | - | - |
| [**v2.1**](https://github.com/ELEC50010-IAC-Ridgewell-Team12/fred/releases/tag/v2.1)* | rv32i | 5-stage pipeline, Harvard | Y | N |
| v3 (WIP) | rv32i + Zicsr + Zmmul (priv m-mode) | modified-Harvard (split cache) | N | N |

\* History prior to first open-source release has been squashed and thus these releases may not be publically visible.

## Usage

Please note: FRED's testbenches requires a recent version of Verilator, as we make use of more modern SystemVerilog constructs, such as interfaces and packed structs. Please ensure you have a recent version of verilator installed. Versions `5.040` onwards are known to be working.

---

1. Clone this repository:

    ```bash
    git clone https://github.com/ELEC50010-IAC-Ridgewell-Team12/fred
    cd fred
    ```

2. Please ensure you have the most recent version of verilator installed. For x64 linux systems, our Makefile can download a known working versions of Verilator and Yosys, by running:

    ```bash
    make toolchain
    ```

3. Run the makefile to see the output of the testbenches:

    ```bash
    make
    ```

4. **(OPTIONAL)** For synthesis, run the following.

    This project primarily targets the [orangecrab](https://orangecrab-fpga.github.io/orangecrab-hardware/) ECP5 board, but also supports the Tang Primer 20k (Gowin GW2A).

    **OrangeCrab (ECP5):**
```bash
    # Install toolchain (linux x64 only)
    make toolchain
    # Synth
    make orangecrab
    # Flash orangecrab via usb
    make dfu-orangecrab
```

    **Tang Primer 20k (Gowin):** (requires Apicula toolchain to be installed separately)
```bash
    # Synth
    make tangprimer20k
    # Load bitstream to SRAM
    make dfu-tangprimer20k-sram
    # Flash bitstream to SPI flash
    make dfu-tangprimer20k-flash
```

## Documentation, assignment details, and repo history

All documentation can be found in the [docs/](/docs/) directory. This originally contained much more coursework-specific information which has been subsequently removed. This repo's commit history has also been squashed with the first public release in order to hide references to module content and personal information.

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md).
