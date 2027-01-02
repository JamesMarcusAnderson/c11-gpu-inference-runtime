 








#include "vbs_rdna2_asm.h"

 

size_t vbs_rdna2_inst_serialize(const vbs_rdna2_inst_t *inst,
                                uint8_t *out) {
    out[0] = (uint8_t)(inst->dw0 & 0xFFu);
    out[1] = (uint8_t)((inst->dw0 >> 8) & 0xFFu);
    out[2] = (uint8_t)((inst->dw0 >> 16) & 0xFFu);
    out[3] = (uint8_t)((inst->dw0 >> 24) & 0xFFu);
    if (!inst->is64)
        return 4;
    out[4] = (uint8_t)(inst->dw1 & 0xFFu);
    out[5] = (uint8_t)((inst->dw1 >> 8) & 0xFFu);
    out[6] = (uint8_t)((inst->dw1 >> 16) & 0xFFu);
    out[7] = (uint8_t)((inst->dw1 >> 24) & 0xFFu);
    return 8;
}

 


static vbs_rdna2_inst_t emit_sopp(vbs_rdna2_op_t kind,
                                  uint16_t simm16) {
    int ok = 0;
    uint16_t op = vbs_rdna2_opcode(kind, &ok);
    vbs_rdna2_inst_t inst;
    if (!ok) {
        inst.dw0 = 0;
        inst.dw1 = 0;
        inst.is64 = 0;
        return inst;
    }
    inst.dw0 = (VBS_RDNA2_ENC_SOPP << 23) |
               ((uint32_t)op << 16) | (uint32_t)simm16;
    inst.dw1 = 0;
    inst.is64 = 0;
    return inst;
}

vbs_rdna2_inst_t vbs_rdna2_emit_s_endpgm(void) {
    return emit_sopp(VBS_RDNA2_OP_S_ENDPGM, 0);
}

vbs_rdna2_inst_t vbs_rdna2_emit_s_barrier(void) {
    return emit_sopp(VBS_RDNA2_OP_S_BARRIER, 0);
}

vbs_rdna2_inst_t vbs_rdna2_emit_s_waitcnt(unsigned vmcnt,
                                          unsigned expcnt,
                                          unsigned lgkmcnt) {
     


    uint16_t simm = (uint16_t)(
            ((vmcnt & 0xFu)) |
            ((expcnt & 0x7u) << 4) |
            ((lgkmcnt & 0x3Fu) << 8) |
            (((vmcnt >> 4) & 0x3u) << 14));
    return emit_sopp(VBS_RDNA2_OP_S_WAITCNT, simm);
}

 




vbs_rdna2_inst_t vbs_rdna2_emit_s_load_dwordx(unsigned sdata,
                                              unsigned sbase_pair,
                                              int32_t offset,
                                              unsigned soffset,
                                              unsigned dwords) {
    vbs_rdna2_op_t kind;
    int ok = 0;
    uint16_t op;
    vbs_rdna2_inst_t inst;

     
    switch (dwords) {
    case 1: kind = VBS_RDNA2_OP_S_LOAD_DWORD; break;
    case 2: kind = VBS_RDNA2_OP_S_LOAD_DWORDX2; break;
    case 4: kind = VBS_RDNA2_OP_S_LOAD_DWORDX4; break;
    case 8: kind = VBS_RDNA2_OP_S_LOAD_DWORDX8; break;
    case 16: kind = VBS_RDNA2_OP_S_LOAD_DWORDX16; break;
    default:
        return VBS_RDNA2_INST_INVALID;
    }

     

    if (dwords == 2 && (sdata & 1u) != 0)
        return VBS_RDNA2_INST_INVALID;
    if (dwords >= 4 && (sdata & 3u) != 0)
        return VBS_RDNA2_INST_INVALID;

     
    if (offset < -1048576 || offset > 1048575)
        return VBS_RDNA2_INST_INVALID;

    op = vbs_rdna2_opcode(kind, &ok);
    if (!ok)
        return VBS_RDNA2_INST_INVALID;

    inst.dw0 = (VBS_RDNA2_ENC_SMEM << 26) |
               ((uint32_t)op << 18) |
               ((uint32_t)(sdata & 0x7Fu) << 6) |
               (uint32_t)(sbase_pair & 0x3Fu);
     
    inst.dw1 = ((uint32_t)(offset & 0x1FFFFF)) |
               ((uint32_t)(soffset & 0x7Fu) << 25);
    inst.is64 = 1;
    return inst;
}

vbs_rdna2_inst_t vbs_rdna2_emit_s_load_dwordx2(unsigned sdata,
                                               unsigned sbase_pair,
                                               int32_t offset) {
    return vbs_rdna2_emit_s_load_dwordx(sdata, sbase_pair, offset,
                                        VBS_RDNA2_SRC_NULL, 2);
}

 


vbs_rdna2_inst_t vbs_rdna2_emit_v_mov_b32(unsigned vdst,
                                          unsigned src0) {
    int ok = 0;
    uint16_t op = vbs_rdna2_opcode(VBS_RDNA2_OP_V_MOV_B32, &ok);
    vbs_rdna2_inst_t inst;
    if (!ok)
        return VBS_RDNA2_INST_INVALID;
    inst.dw0 = (VBS_RDNA2_ENC_VOP1 << 25) |
               ((uint32_t)(vdst & 0xFFu) << 17) |
               ((uint32_t)op << 9) |
               (uint32_t)(src0 & 0x1FFu);
    inst.dw1 = 0;
    inst.is64 = 0;
    return inst;
}

 



vbs_rdna2_inst_t vbs_rdna2_emit_v_add_nc_u32(unsigned vdst,
                                             unsigned src0,
                                             unsigned vsrc1) {
    int ok = 0;
    uint16_t op = vbs_rdna2_opcode(VBS_RDNA2_OP_V_ADD_NC_U32, &ok);
    vbs_rdna2_inst_t inst;
    if (!ok)
        return VBS_RDNA2_INST_INVALID;
    inst.dw0 = ((uint32_t)op << 25) |
               ((uint32_t)(vdst & 0xFFu) << 17) |
               ((uint32_t)(vsrc1 & 0xFFu) << 9) |
               (uint32_t)(src0 & 0x1FFu);
    inst.dw1 = 0;
    inst.is64 = 0;
    return inst;
}

 


static uint32_t vop3_src_word(unsigned src0, unsigned src1,
                              unsigned src2) {
    return (uint32_t)(src0 & 0x1FFu) |
           ((uint32_t)(src1 & 0x1FFu) << 9) |
           ((uint32_t)(src2 & 0x1FFu) << 18);
}

 





vbs_rdna2_inst_t vbs_rdna2_emit_vop3a(vbs_rdna2_op_t kind,
                                      unsigned vdst,
                                      unsigned src0,
                                      unsigned src1,
                                      unsigned src2) {
    const vbs_rdna2_op_entry_t *e = vbs_rdna2_op_lookup(kind);
    vbs_rdna2_inst_t inst;
    if (!e || e->fmt != VBS_RDNA2_FMT_VOP3A || !e->sourced)
        return VBS_RDNA2_INST_INVALID;
    inst.dw0 = (VBS_RDNA2_ENC_VOP3 << 26) |
               ((uint32_t)e->opcode << 16) |
               (uint32_t)(vdst & 0xFFu);
    inst.dw1 = vop3_src_word(src0, src1, src2);
    inst.is64 = 1;
    return inst;
}

 




vbs_rdna2_inst_t vbs_rdna2_emit_v_add_co_u32(unsigned vdst,
                                             unsigned sdst,
                                             unsigned src0,
                                             unsigned src1,
                                             unsigned src2) {
    int ok = 0;
    uint16_t op = vbs_rdna2_opcode(VBS_RDNA2_OP_V_ADD_CO_U32, &ok);
    vbs_rdna2_inst_t inst;
    if (!ok)
        return VBS_RDNA2_INST_INVALID;
    inst.dw0 = (VBS_RDNA2_ENC_VOP3 << 26) |
               ((uint32_t)op << 16) |
               ((uint32_t)(sdst & 0x7Fu) << 8) |
               (uint32_t)(vdst & 0xFFu);
    inst.dw1 = vop3_src_word(src0, src1, src2);
    inst.is64 = 1;
    return inst;
}

 





static vbs_rdna2_inst_t emit_flat(vbs_rdna2_op_t kind,
                                  unsigned addr_vgpr,
                                  unsigned data_vgpr,
                                  unsigned saddr,
                                  unsigned vdst,
                                  int16_t offset) {
    int ok = 0;
    uint16_t op = vbs_rdna2_opcode(kind, &ok);
    vbs_rdna2_inst_t inst;
    if (!ok)
        return VBS_RDNA2_INST_INVALID;
     
    if (offset < -2048 || offset > 2047)
        return VBS_RDNA2_INST_INVALID;
    inst.dw0 = (VBS_RDNA2_ENC_FLAT << 26) |
               ((uint32_t)op << 18) |
               ((uint32_t)VBS_RDNA2_SEG_GLOBAL << 14) |
               (uint32_t)(offset & 0xFFF);
    inst.dw1 = (uint32_t)(addr_vgpr & 0xFFu) |
               ((uint32_t)(data_vgpr & 0xFFu) << 8) |
               ((uint32_t)(saddr & 0x7Fu) << 16) |
               ((uint32_t)(vdst & 0xFFu) << 24);
    inst.is64 = 1;
    return inst;
}

vbs_rdna2_inst_t vbs_rdna2_emit_global_load_dword(
        unsigned vdst, unsigned addr_vgpr, unsigned saddr,
        int16_t offset) {
     
    return emit_flat(VBS_RDNA2_OP_GLOBAL_LOAD_DWORD, addr_vgpr, 0,
                     saddr, vdst, offset);
}

vbs_rdna2_inst_t vbs_rdna2_emit_global_load_dword_addtid(
        unsigned vdst, unsigned saddr, int16_t offset) {
     


    return emit_flat(VBS_RDNA2_OP_GLOBAL_LOAD_DWORD_ADDTID, 0, 0,
                     saddr, vdst, offset);
}

vbs_rdna2_inst_t vbs_rdna2_emit_global_store_dword(
        unsigned vdata, unsigned addr_vgpr, unsigned saddr,
        int16_t offset) {
     
    return emit_flat(VBS_RDNA2_OP_GLOBAL_STORE_DWORD, addr_vgpr,
                     vdata, saddr, 0, offset);
}

vbs_rdna2_inst_t vbs_rdna2_emit_global_store_dword_addtid(
        unsigned vdata, unsigned saddr, int16_t offset) {
     

    return emit_flat(VBS_RDNA2_OP_GLOBAL_STORE_DWORD_ADDTID, 0,
                     vdata, saddr, 0, offset);
}
