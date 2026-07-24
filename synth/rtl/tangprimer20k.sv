// Top level module for Gowin Tang Primer 20K board

module tangprimer20k (
    input  logic clk,
    input  logic key_i,
    output logic [2:0] led
);

  logic [31:0] a0;
  logic clk_w, locked;

  logic GND = 1'b0;

  // Generate a slower clock (27MHz -> 12MHz)
  rPLL #(
    .DEVICE         ("GW2A-18"),
    .FCLKIN         ("27"),
    .FBDIV_SEL      (63),
    .IDIV_SEL       (2),
    .ODIV_SEL       (48),
    .CLKFB_SEL      ("internal"),
    .CLKOUTD3_SRC   ("CLKOUT"),
    .CLKOUTD_BYPASS ("true"),
    .CLKOUTD_SRC    ("CLKOUT"),
    .CLKOUTP_BYPASS ("false"),
    .CLKOUTP_DLY_STEP(0),
    .CLKOUTP_FT_DIR (1'b1),
    .CLKOUT_BYPASS  ("false"),
    .CLKOUT_DLY_STEP(0),
    .CLKOUT_FT_DIR  (1'b1),
    .DUTYDA_SEL     ("1000"),
    .DYN_DA_EN      ("false"),
    .DYN_FBDIV_SEL  ("false"),
    .DYN_IDIV_SEL   ("false"),
    .DYN_ODIV_SEL   ("false"),
    .DYN_SDIV_SEL   (2),
    .PSDA_SEL       ("0000")
  ) pll (
    .CLKOUT (clk_w),
    .LOCK   (locked),
    .CLKIN  (clk),
    .CLKFB  (GND),
    .RESET  (GND),
    .RESET_P(GND),
    .FBDSEL ({GND,GND,GND,GND,GND,GND}),
    .IDSEL  ({GND,GND,GND,GND,GND,GND}),
    .ODSEL  ({GND,GND,GND,GND,GND,GND}),
    .DUTYDA ({GND,GND,GND,GND}),
    .PSDA   ({GND,GND,GND,GND}),
    .FDLY   ({GND,GND,GND,GND})
  );

  // CPU
  fred #(
      .ROM_FILE ("synth/program.hex"),
      .DATA_FILE("synth/data.hex")
  ) CPU (
      .clk(clk_w),               // slower clock
      .rst(~key_i || ~locked),   // hold rst until clock is stable
      .a0 (a0)                   // a0 register
  );

  assign led = a0[2:0];

endmodule
