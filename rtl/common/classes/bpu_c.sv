class bpu_c #(
    parameter  int  XLEN  = 32,
    localparam type XWORD = logic [XLEN-1:0]
);

  typedef fred_types::branch_e branch_e;

  typedef struct packed {
    logic we, branch_taken;
    XWORD branch_instr_addr;
    logic [1:0] fsm;
    branch_e branch_type;
    XWORD branch_target;
  } bpu_write_t  /* verilator public */;

endclass  //bpu_c
