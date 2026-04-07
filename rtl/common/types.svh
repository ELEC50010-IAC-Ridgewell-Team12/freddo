// This is neccessary for verilator to export types from a parameterised class
// and pass them as type parameter T to pipe_reg.
// Yes, it's stupid.
// However, we can reuse this in rtl/stages/* for in, out for the sake of readability.
// which itself is only needed because verilator doesn't support 'alias' or variable renaming in modports.
// I'm starting to hate verilator.
// See https://github.com/verilator/verilator/issues/6627

// The latter syntax should be preferred for the sv2v/yosys toolchain.
// However, verilator either segfaults or has some other internal error if we do not:
// - use the former in fred.sv
// - use the latter everywhere else (eg. in stages).

`ifdef FRED_SV
`ifndef SYNTHESIS
`define TYPES_A
`endif
`endif

`ifdef TYPES_A
typedef pipeline_c#(XLEN) pipe_c_t;
typedef pipe_c_t::if_id_t if_id_t;
typedef pipe_c_t::id_ex_t id_ex_t;
typedef pipe_c_t::ex_mem_t ex_mem_t;
typedef pipe_c_t::mem_wb_t mem_wb_t;
`else
typedef pipeline_c#(XLEN)::if_id_t if_id_t;
typedef pipeline_c#(XLEN)::id_ex_t id_ex_t;
typedef pipeline_c#(XLEN)::ex_mem_t ex_mem_t;
typedef pipeline_c#(XLEN)::mem_wb_t mem_wb_t;
`endif

`undef TYPES_A
