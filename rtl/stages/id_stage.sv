module id_stage #(
    parameter  int  XLEN  = 32,
    parameter  int  ILEN  = 32,
    localparam type XWORD = logic [XLEN-1:0],
    localparam type IWORD = logic [ILEN-1:0]
) (
    haz_if.id haz,
    branch_if.id bra,
    pipeline_if.id pipe,
    input IWORD instr
);

  `include "types.svh"

  if_id_t in = pipe.if_id_out;
  id_ex_t out;
  assign pipe.id_ex_in = out;

  ctrl_id_ex_t ctrl;
  XWORD imm;

  ctrl_unit ctrlUnit (.*);

  imm_dec immDec (.*);

  // pipeIf
  assign out = '{
          ctrl: ctrl,
          imm: imm,
          pc: in.pc,
          pc_plus_four: in.pc_plus_four,
          pc_plus_imm: in.pc + imm,
          rs1: instr[19:15],
          rs2: instr[24:20],
          rd: instr[11:7],
          fsm: in.fsm
      };

  // hazIf
  assign haz.rs1_id = out.rs1, haz.rs2_id = out.rs2;

  // branchIf
  assign bra.pc_id = in.pc, bra.pc_plus_imm_id = out.pc_plus_imm, bra.branch_id = out.ctrl.branch;


endmodule
