package ctrl_types;

  import fred_types::*;

  typedef struct packed {
    alu_op_e alu_op;
    logic alu_src, reg_we, branch_eq;  // Take BR in ID stage if branch_eq == alu.eq
    branch_e branch;  // Branch type (JAL/JALR/BR)
    reg_src_e reg_src;
    d_mem_t data;
  } ctrl_id_ex_t  /* verilator public */;

  typedef struct packed {
    logic reg_we;
    reg_src_e reg_src;
    d_mem_t data;
  } ctrl_ex_mem_t  /* verilator public */;

  typedef struct packed {
    logic reg_we;
    reg_src_e reg_src;
  } ctrl_mem_wb_t  /* verilator public */;

endpackage  //ctrl_types
