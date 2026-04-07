// Pipeline interface definitions

// Parameterised structs are not a thing,
// nor will most toolchains handle parameterised packages nicely.
// Hence, until I can think of a better solution, this will do.
// Yes, we haven't actually implemented anything other than XLEN=32,
// but that's not the point.
// May require some fuckery to get pipe_reg playing ball.
// - Thomas

class pipeline_c #(
    parameter int XLEN = 32,
    localparam type XWORD = logic [XLEN-1:0],
    localparam type RADDR = logic [$clog2(XLEN)-1:0]
);

  typedef ctrl_types::ctrl_id_ex_t ctrl_id_ex_t;
  typedef ctrl_types::ctrl_ex_mem_t ctrl_ex_mem_t;
  typedef ctrl_types::ctrl_mem_wb_t ctrl_mem_wb_t;

  // IF -> ID
  typedef struct packed {
    XWORD pc, pc_plus_four;
    logic [1:0] fsm;
  } if_id_t;

  // ID -> EX
  typedef struct packed {
    ctrl_id_ex_t ctrl;
    XWORD imm, pc, pc_plus_four, pc_plus_imm;
    RADDR rs1, rs2, rd;
    logic [1:0] fsm;
  } id_ex_t;

  // EX -> MEM
  typedef struct packed {
    ctrl_ex_mem_t ctrl;
    XWORD imm, pc_plus_four, pc_plus_imm, res, rs2_val;
    RADDR rd;
  } ex_mem_t;

  // MEM -> WB
  typedef struct packed {
    ctrl_mem_wb_t ctrl;
    XWORD imm, pc_plus_four, pc_plus_imm, res;
    RADDR rd;
  } mem_wb_t;

endclass  //pipeline_c
