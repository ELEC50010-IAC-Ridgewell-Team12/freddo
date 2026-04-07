module hazard_unit (
    haz_if.haz haz
);

  import fred_types::*;

  logic load_use_flush_ex, control_flush_ex;

  // Control Hazard
  always_comb begin
    unique case (haz.num_flush_cycles)
      2'b00: begin
        haz.flush_id = 0;
        control_flush_ex = 0;
      end
      2'b01: begin
        haz.flush_id = 0;
        control_flush_ex = 1;
      end
      default: begin  // shouldn't happen
        haz.flush_id = 0;
        control_flush_ex = 0;
      end
    endcase
  end

  // Data Hazard
  always_comb begin
    // WB Forwarding
    priority case ({
      haz.rs1_ex, 1'b1
    })
      1:          haz.fwd_rs1 = FWD_NO;  // never forward x0
      haz.rd_mem: haz.fwd_rs1 = FWD_MEM;
      haz.rd_wb:  haz.fwd_rs1 = FWD_WB;
      default:    haz.fwd_rs1 = FWD_NO;
    endcase

    priority case ({
      haz.rs2_ex, 1'b1
    })
      1:          haz.fwd_rs2 = FWD_NO;  // never forward x0
      haz.rd_mem: haz.fwd_rs2 = FWD_MEM;
      haz.rd_wb:  haz.fwd_rs2 = FWD_WB;
      default:    haz.fwd_rs2 = FWD_NO;
    endcase
  end

  // Load-use Hazard
  always_comb begin
    if ((haz.rs1_id == haz.rd_ex || haz.rs2_id == haz.rd_ex)&&(haz.reg_src_ex == REG_SRC_DMEM))
    begin
      haz.stall_id = 1;
      haz.stall_if = 1;
      load_use_flush_ex = 1;
    end else begin
      haz.stall_id = 0;
      haz.stall_if = 0;
      load_use_flush_ex = 0;
    end
  end

  assign haz.flush_ex = load_use_flush_ex || control_flush_ex;

endmodule
