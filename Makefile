# Modified from https://github.com/orangecrab-fpga/orangecrab-examples/blob/main/verilog/blink/Makefile and https://github.com/YosysHQ/apicula/blob/master/examples/Makefile

PROJ := fred

# Specify hardware revision of your OrangeCrab: `r0.1` or `r0.2` or `r0.2.1`
VERSION ?= r0.2.1
# `25F` or `85F`
DENSITY ?= 25F

# Clock speed MHz
CLK ?= 12

# verbose
V ?= 0

TOP = orangecrab # Default, overriden by all relevant make sequences

# Out dir
SYNTH_DIR := synth
OUT_DIR := $(SYNTH_DIR)/out
ORANGECRAB_PLL_FILE := $(OUT_DIR)/pll

# Toolchain
TOOLCHAIN_URL := https://github.com/YosysHQ/oss-cad-suite-build/releases/download/2025-12-08/oss-cad-suite-linux-x64-20251208.tgz
TOOLCHAIN_DIR := $(SYNTH_DIR)/oss-cad-suite
TOOLCHAIN_BIN = $(TOOLCHAIN_DIR)/bin
TOOLCHAIN_FILE := $(SYNTH_DIR)/$(notdir $(TOOLCHAIN_URL))

export PATH := $(TOOLCHAIN_BIN):$(PATH)

ifneq (,$(findstring 85,$(DENSITY)))
	NEXTPNR_DENSITY:=--85k
else
	NEXTPNR_DENSITY:=--25k
endif

ifeq ($(V),1)
	SV2V_VERBOSE := -v
else
	SV2V_VERBOSE :=
endif

# RTL files
RTL_DIR := rtl
SVH_DIR := $(RTL_DIR)/common/
SV_FILES := $(shell find $(RTL_DIR) -name "*.sv") \
	${SYNTH_DIR}/rtl/${TOP}.sv

# --- Gowin / Tang Primer 20k toolchain ---
GOWIN_YOSYS ?= yosys
GOWIN_NEXTPNR ?= nextpnr-himbaechel
GOWIN_NEXTPNR_FLAGS ?= --timing-allow-fail -r
GOWIN_YOSYS_FLAGS ?= -setundef

.PHONY: tb orangecrab tangprimer20k dfu-orangecrab dfu-tangprimer20k-sram dfu-tangprimer20k-flash show toolchain clean clean-toolchain

tb:
	@./tb/doit.sh

# --- OrangeCrab (ECP5) ---

orangecrab: TOP := orangecrab
orangecrab: $(OUT_DIR)/$(PROJ).dfu | $(OUT_DIR)

dfu-orangecrab: TOP := orangecrab
dfu-orangecrab: $(OUT_DIR)/$(PROJ).dfu | $(OUT_DIR)
	dfu-util --alt 0 -D $<

show-orangecrab: TOP := orangecrab
show-orangecrab: $(OUT_DIR)/$(PROJ).svg $(OUT_DIR)/$(PROJ).png | $(OUT_DIR)

%.svg: %.v
	yosys -p "read_verilog -sv -defer $<; synth_ecp5 -run :coarse -top $(TOP); uniquify; show -format svg -prefix $(basename $@) -colors 1 -wireshape plaintext $(TOP).CPU"

%.png: %.svg
	convert $< $@

$(OUT_DIR)/$(PROJ)-orangecrab.v: $(SV_FILES) $(SVH_DIR) $(ORANGECRAB_PLL_FILE).v | $(OUT_DIR)
	sv2v $(SV2V_VERBOSE) -Ealways -DSYNTHESIS -I $(SVH_DIR) $(SV_FILES) $(ORANGECRAB_PLL_FILE).v -w $@

$(ORANGECRAB_PLL_FILE).v: | $(OUT_DIR)
	ecppll -i 48 -o $(CLK) -f $(ORANGECRAB_PLL_FILE).v

# Build the yosys script.
# The script will call read_verilog
# Then, the script will execute synth_ecp5, looking for the top module named $(TOP)
# Lastly, it will write the json output for nextpnr-ecp5 to use as input.
%.ys: %.v
	$(file >$@)
	$(file >>$@,read_verilog -sv -defer $<)
	$(file >>$@,synth_ecp5 -top $(TOP))
	$(file >>$@,write_json "$(basename $@).json")

# Run the yosys script to synthasize the logic and netlist (in json format)
# to provide for nextpnr-ecp5.
%.json: %.ys
	yosys -s "$<"

# Run nextpnr-ecp5 to place the logic components and route the nets to pins.
%_out.config: %.json
	nextpnr-ecp5 --json $< --textcfg $@ $(NEXTPNR_DENSITY) --package CSFBGA285 --lpf synth/orangecrab_${VERSION}.pcf

# Generate the final bitstream from the pnr output.
%.bit: %_out.config
	ecppack --compress --freq 38.8 --input $< --bit $@

# Add OrangeCrab's USB VID/PID to the bitstream, so it's ready for DFU xfer to the bootloader.
%.dfu: %.bit
	cp -a $< $@
	dfu-suffix -v 1209 -p 5af0 -a $@

# --- Tang Primer 20k (Gowin) ---
# Reuses $(OUT_DIR)/$(PROJ)-primer20k.v as the synthesis input.

tangprimer20k: TOP := tangprimer20k
tangprimer20k: $(OUT_DIR)/$(PROJ)-primer20k.fs

dfu-tangprimer20k-sram: TOP := tangprimer20k
dfu-tangprimer20k-sram: $(OUT_DIR)/$(PROJ)-primer20k.fs
	openFPGALoader -b tangprimer20k $<

dfu-tangprimer20k-flash: TOP := tangprimer20k
dfu-tangprimer20k-flash: $(OUT_DIR)/$(PROJ)-primer20k.fs
	openFPGALoader -b tangprimer20k -f $<

%-primer20k.fs: %-primer20k.json
	gowin_pack -c -d GW2A-18 -o $@ $<

%-primer20k.json: %-primer20k-synth.json synth/primer20k.cst
	$(GOWIN_NEXTPNR) $(GOWIN_NEXTPNR_FLAGS) --json $< --write $@ --device GW2A-LV18PG256C8/I7 --vopt family=GW2A-18 --vopt cst=synth/primer20k.cst

%-primer20k-synth.json: %-primer20k.v
	$(GOWIN_YOSYS) -D LEDS_NR=6 -D OSC_TYPE_OSC -D INV_BTN=0 -D CPU_FREQ=27 -D BAUD_RATE=115200 -D NUM_HCLK=5 -p "read_verilog -sv $^; synth_gowin -top $(TOP) -json $@ -family gw2a $(GOWIN_YOSYS_FLAGS)"

$(OUT_DIR)/$(PROJ)-primer20k.v: $(SV_FILES) $(SVH_DIR) | $(OUT_DIR)
	sv2v $(SV2V_VERBOSE) -Ealways -DSYNTHESIS -I $(SVH_DIR) $(SV_FILES) -w $@

# where gowin rules end

# and common/toolchain rules start pls

$(OUT_DIR):
	mkdir -p $@

toolchain: $(TOOLCHAIN_DIR)

$(TOOLCHAIN_DIR):
	if [ ! -f $(TOOLCHAIN_FILE) ]; then \
		wget -O $(TOOLCHAIN_FILE) $(TOOLCHAIN_URL); \
	fi
	if [ ! -d $(TOOLCHAIN_DIR) ]; then \
		tar -xvf $(TOOLCHAIN_FILE) -C $(SYNTH_DIR); \
	fi

clean:
	rm -f $(OUT_DIR)/*

clean-toolchain:
	rm -r $(TOOLCHAIN_FILE) $(TOOLCHAIN_DIR)
