 
















































#include "vbs_turing_vecadd.h"

size_t vbs_turing_vecadd_build(vbs_turing_inst_t *out,
                               size_t capacity) {
    if (!out || capacity < VBS_TURING_VECADD_NUM_INSTS)
        return 0;

    const unsigned PT = VBS_TURING_PRED_PT;
    size_t i = 0;

     
#define CTRL(s, y, w, r, m) ((vbs_turing_ctrl_t){ (s), (y), (w), (r), (m) })

     
    out[i++] = vbs_turing_emit_ldc(VBS_TURING_VECADD_R_A_LO, 0,
                                   VBS_TURING_VECADD_CB_A_OFF, 1,
                                   PT, CTRL(1, 1, 0, 7, 0));
    out[i++] = vbs_turing_emit_ldc(VBS_TURING_VECADD_R_B_LO, 0,
                                   VBS_TURING_VECADD_CB_B_OFF, 1,
                                   PT, CTRL(1, 1, 0, 7, 0));
    out[i++] = vbs_turing_emit_ldc(VBS_TURING_VECADD_R_C_LO, 0,
                                   VBS_TURING_VECADD_CB_C_OFF, 1,
                                   PT, CTRL(1, 1, 0, 7, 0));
    out[i++] = vbs_turing_emit_ldc(VBS_TURING_VECADD_R_NTID, 0,
                                   VBS_TURING_VECADD_CB_NTID_OFF, 0,
                                   PT, CTRL(1, 1, 0, 7, 0));
    out[i++] = vbs_turing_emit_ldc(VBS_TURING_VECADD_R_N, 0,
                                   VBS_TURING_VECADD_CB_N_OFF, 0,
                                   PT, CTRL(1, 1, 0, 7, 0));

     
    out[i++] = vbs_turing_emit_s2r(VBS_TURING_VECADD_R_TID,
                                   VBS_TURING_SR_TID_X,
                                   PT, CTRL(1, 1, 1, 7, 0));
    out[i++] = vbs_turing_emit_s2r(VBS_TURING_VECADD_R_CTAID,
                                   VBS_TURING_SR_CTAID_X,
                                   PT, CTRL(1, 1, 1, 7, 0));

     
    out[i++] = vbs_turing_emit_imad(VBS_TURING_VECADD_R_IDX,
                                    VBS_TURING_VECADD_R_CTAID,
                                    VBS_TURING_VECADD_R_NTID,
                                    VBS_TURING_VECADD_R_TID,
                                    PT, CTRL(1, 1, 2, 7, 0x3));

     
    out[i++] = vbs_turing_emit_isetp_ge_u32(0,
                                            VBS_TURING_VECADD_R_IDX,
                                            VBS_TURING_VECADD_R_N,
                                            PT, CTRL(1, 1, 3, 7, 0x5));

     
    out[i++] = vbs_turing_emit_exit(0, CTRL(5, 1, 7, 7, 0x8));

     
    out[i++] = vbs_turing_emit_imad_wide_imm(
            VBS_TURING_VECADD_R_A_LO, VBS_TURING_VECADD_R_IDX, 4,
            VBS_TURING_VECADD_R_A_LO,
            PT, CTRL(1, 1, 4, 7, 0x5));
    out[i++] = vbs_turing_emit_imad_wide_imm(
            VBS_TURING_VECADD_R_B_LO, VBS_TURING_VECADD_R_IDX, 4,
            VBS_TURING_VECADD_R_B_LO,
            PT, CTRL(1, 1, 4, 7, 0x5));
    out[i++] = vbs_turing_emit_imad_wide_imm(
            VBS_TURING_VECADD_R_C_LO, VBS_TURING_VECADD_R_IDX, 4,
            VBS_TURING_VECADD_R_C_LO,
            PT, CTRL(1, 1, 4, 7, 0x5));

     
    out[i++] = vbs_turing_emit_ldg(VBS_TURING_VECADD_R_AVAL,
                                   VBS_TURING_VECADD_R_A_LO, 0,
                                   PT, CTRL(1, 1, 0, 7, 0x10));
    out[i++] = vbs_turing_emit_ldg(VBS_TURING_VECADD_R_BVAL,
                                   VBS_TURING_VECADD_R_B_LO, 0,
                                   PT, CTRL(1, 1, 0, 7, 0x10));

     

    out[i++] = vbs_turing_emit_fadd(VBS_TURING_VECADD_R_SUM,
                                    VBS_TURING_VECADD_R_AVAL,
                                    VBS_TURING_VECADD_R_BVAL,
                                    PT, CTRL(5, 0, 7, 7, 0x1));

     
    out[i++] = vbs_turing_emit_stg(VBS_TURING_VECADD_R_C_LO,
                                   VBS_TURING_VECADD_R_SUM, 0,
                                   PT, CTRL(2, 1, 7, 7, 0));

     
    out[i++] = vbs_turing_emit_exit(PT, CTRL(5, 1, 7, 7, 0));

#undef CTRL
    return i;   
}

void vbs_turing_vecadd_serialize(
        uint8_t out[VBS_TURING_VECADD_CODE_SIZE]) {
    vbs_turing_inst_t insts[VBS_TURING_VECADD_NUM_INSTS];
    size_t n = vbs_turing_vecadd_build(insts,
                                       VBS_TURING_VECADD_NUM_INSTS);
    for (size_t i = 0; i < n; i++)
        vbs_turing_sass_serialize(&insts[i], out + i * 16);
}
