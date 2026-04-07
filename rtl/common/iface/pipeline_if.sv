interface pipeline_if #(
    parameter int XLEN = 32,
    localparam type XWORD = logic [XLEN-1:0],
    localparam type RADDR = logic [$clog2(XLEN)-1:0]
);

  `include "types.svh"

  if_id_t if_id_in, if_id_out;
  id_ex_t id_ex_in, id_ex_out;
  ex_mem_t ex_mem_in, ex_mem_out;
  mem_wb_t mem_wb_in, mem_wb_out;

  // Annoyingly verilator doesn't support dot syntax here to rename ports,
  // nor does it support alias.
  // We also can't define the structs in another package
  // or we won't be able to parameterise them.
  modport if_(output if_id_in);
  modport id(input if_id_out, output id_ex_in);
  modport ex(input id_ex_out, output ex_mem_in);
  modport mem(input ex_mem_out, output mem_wb_in);
  modport wb(input mem_wb_out);

endinterface  //pipeline_if
