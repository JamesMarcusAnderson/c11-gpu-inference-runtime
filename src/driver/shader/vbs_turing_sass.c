 





















#include "vbs_turing_sass.h"

 
 
 
 
 

#define OPCODE_SHIFT   0u    
#define PRED_SHIFT     12u   
#define RD_SHIFT       16u   
#define RS0_SHIFT      24u   
#define RS1_SHIFT      32u   
#define IS0W24_SHIFT   40u   
#define RS2_SHIFT      0u    
#define CTRL_SHIFT     41u   

 
#define ICR_SHIFT      8u
#define ICR_MASK       0xF00u

 


#define CS1_SHIFT      32u
#define C34_SHIFT      48u

uint64_t vbs_turing_ctrl_pack(vbs_turing_ctrl_t ctrl) {
     

    uint64_t v = 0;
    v |= (uint64_t)(ctrl.stall & 0xFu);
    v |= (uint64_t)(ctrl.yield & 0x1u) << 4;
    v |= (uint64_t)(ctrl.wrtdb & 0x7u) << 5;
    v |= (uint64_t)(ctrl.readb & 0x7u) << 8;
    v |= (uint64_t)(ctrl.watdb & 0x1Fu) << 11;
    return v;
}

uint16_t vbs_turing_opcode(vbs_turing_op_t kind, int *ok) {
    if (kind < 0 || kind >= VBS_TURING_OP_COUNT) {
        if (ok) *ok = 0;
        return 0;
    }
    if (!VBS_TURING_OPCODE_TABLE[kind].sourced) {
         
        if (ok) *ok = 0;
        return 0;
    }
    if (ok) *ok = 1;
    return VBS_TURING_OPCODE_TABLE[kind].code;
}

void vbs_turing_sass_serialize(const vbs_turing_inst_t *inst,
                               uint8_t out[16]) {
     

    uint64_t hi = inst->hi;
    uint64_t lo = inst->lo;
    for (int i = 0; i < 8; i++) {
        out[i] = (uint8_t)(hi & 0xFFu);
        hi >>= 8;
        out[8 + i] = (uint8_t)(lo & 0xFFu);
        lo >>= 8;
    }
}

 
 
 

 

static vbs_turing_inst_t begin_inst(vbs_turing_op_t kind,
                                    unsigned pred,
                                    vbs_turing_ctrl_t ctrl) {
    int ok = 0;
    uint16_t code = vbs_turing_opcode(kind, &ok);
    vbs_turing_inst_t in;
     


    in.hi = (uint64_t)(ok ? code : 0);
    in.hi |= (uint64_t)(pred & 0xFu) << PRED_SHIFT;
    in.lo = vbs_turing_ctrl_pack(ctrl) << CTRL_SHIFT;
    return in;
}

 





static void apply_icr(vbs_turing_inst_t *in, unsigned icr) {
    in->hi = (in->hi & ~(uint64_t)ICR_MASK) |
             ((uint64_t)(icr & 0xFu) << ICR_SHIFT);
}

 
static uint64_t const_bits(unsigned value, unsigned shift) {
    return ((uint64_t)value << 6) << shift;
}

 

vbs_turing_inst_t vbs_turing_emit_ldc(unsigned rd, unsigned bank,
                                      unsigned offset, int is64,
                                      unsigned pred,
                                      vbs_turing_ctrl_t ctrl) {
    vbs_turing_inst_t in = begin_inst(VBS_TURING_OP_LDC, pred, ctrl);
     
    in.hi |= (uint64_t)(rd & 0xFFu) << RD_SHIFT;
    in.hi |= (uint64_t)0xFFu << RS0_SHIFT;
    in.hi |= const_bits(offset, CS1_SHIFT);
    in.hi |= const_bits(bank, C34_SHIFT);
     
    in.lo |= (uint64_t)(is64 ? VBS_TURING_TYPE_64
                             : VBS_TURING_TYPE_32)
             << VBS_TURING_TYPE_SHIFT;
    return in;
}

vbs_turing_inst_t vbs_turing_emit_s2r(unsigned rd, unsigned sr,
                                      unsigned pred,
                                      vbs_turing_ctrl_t ctrl) {
    vbs_turing_inst_t in = begin_inst(VBS_TURING_OP_S2R, pred, ctrl);
    in.hi |= (uint64_t)(rd & 0xFFu) << RD_SHIFT;
     
    in.lo |= (uint64_t)(sr & 0x1FFu) << VBS_TURING_SR_SHIFT;
    return in;
}

 



static void imad_operands(vbs_turing_inst_t *in, unsigned rd,
                          unsigned rs0, unsigned rs2) {
    in->hi |= (uint64_t)(rd & 0xFFu) << RD_SHIFT;
    in->hi |= (uint64_t)(rs0 & 0xFFu) << RS0_SHIFT;
    in->lo |= (uint64_t)(rs2 & 0xFFu) << RS2_SHIFT;
     
    in->lo |= (uint64_t)VBS_TURING_INT_TYPE_S32
              << VBS_TURING_INT_TYPE_SHIFT;
    in->lo |= VBS_TURING_NOPD0 | VBS_TURING_NOPS0;
}

 


static void mem_op_flags(vbs_turing_inst_t *in) {
    in->lo |= 1u << VBS_TURING_E_BIT;
    in->lo |= (uint64_t)VBS_TURING_TYPE_32 << VBS_TURING_TYPE_SHIFT;
    in->lo |= (uint64_t)VBS_TURING_SCOPE_SYS
              << VBS_TURING_SCOPE_SHIFT;
    in->lo |= (uint64_t)VBS_TURING_STRONG_DEFAULT
              << VBS_TURING_STRONG_SHIFT;
    in->lo |= (uint64_t)VBS_TURING_CACHE_DEFAULT
              << VBS_TURING_CACHE_SHIFT;
}

vbs_turing_inst_t vbs_turing_emit_imad(unsigned rd, unsigned rs0,
                                       unsigned rs1, unsigned rs2,
                                       unsigned pred,
                                       vbs_turing_ctrl_t ctrl) {
    vbs_turing_inst_t in = begin_inst(VBS_TURING_OP_IMAD, pred, ctrl);
    imad_operands(&in, rd, rs0, rs2);
    in.hi |= (uint64_t)(rs1 & 0xFFu) << RS1_SHIFT;
    return in;
}

vbs_turing_inst_t vbs_turing_emit_imad_wide_imm(
        unsigned rd, unsigned rs0, uint32_t imm, unsigned rs2,
        unsigned pred, vbs_turing_ctrl_t ctrl) {
    vbs_turing_inst_t in = begin_inst(VBS_TURING_OP_IMAD_WIDE,
                                      pred, ctrl);
     
    apply_icr(&in, VBS_TURING_ICR_IS1);
    imad_operands(&in, rd, rs0, rs2);
    in.hi |= (uint64_t)imm << RS1_SHIFT;
    return in;
}

vbs_turing_inst_t vbs_turing_emit_iadd3(unsigned rd, unsigned rs0,
                                        unsigned rs1, unsigned rs2,
                                        unsigned pred,
                                        vbs_turing_ctrl_t ctrl) {
    vbs_turing_inst_t in = begin_inst(VBS_TURING_OP_IADD3, pred, ctrl);
    in.hi |= (uint64_t)(rd & 0xFFu) << RD_SHIFT;
    in.hi |= (uint64_t)(rs0 & 0xFFu) << RS0_SHIFT;
    in.hi |= (uint64_t)(rs1 & 0xFFu) << RS1_SHIFT;
    in.lo |= (uint64_t)(rs2 & 0xFFu) << RS2_SHIFT;
    in.lo |= VBS_TURING_NOPD0 | VBS_TURING_NOPD1 |
             VBS_TURING_NOPS0 | VBS_TURING_NOPS1;
    return in;
}

vbs_turing_inst_t vbs_turing_emit_iadd3_imm(
        unsigned rd, unsigned rs0, uint32_t imm, unsigned rs2,
        unsigned pred, vbs_turing_ctrl_t ctrl) {
    vbs_turing_inst_t in = begin_inst(VBS_TURING_OP_IADD3, pred, ctrl);
     

    apply_icr(&in, VBS_TURING_ICR_IS1);
    in.hi |= (uint64_t)(rd & 0xFFu) << RD_SHIFT;
    in.hi |= (uint64_t)(rs0 & 0xFFu) << RS0_SHIFT;
    in.hi |= (uint64_t)imm << RS1_SHIFT;
    in.lo |= (uint64_t)(rs2 & 0xFFu) << RS2_SHIFT;
    in.lo |= VBS_TURING_NOPD0 | VBS_TURING_NOPD1 |
             VBS_TURING_NOPS0 | VBS_TURING_NOPS1;
    return in;
}

vbs_turing_inst_t vbs_turing_emit_ldg(unsigned rd, unsigned rs0,
                                      uint32_t offset24,
                                      unsigned pred,
                                      vbs_turing_ctrl_t ctrl) {
    vbs_turing_inst_t in = begin_inst(VBS_TURING_OP_LDG, pred, ctrl);
    in.hi |= (uint64_t)(rd & 0xFFu) << RD_SHIFT;
    in.hi |= (uint64_t)(rs0 & 0xFFu) << RS0_SHIFT;
    in.hi |= (uint64_t)(offset24 & 0xFFFFFFu) << IS0W24_SHIFT;
     


    mem_op_flags(&in);
    in.lo |= (uint64_t)VBS_TURING_PRED_PT << 17;  
    return in;
}

vbs_turing_inst_t vbs_turing_emit_stg(unsigned rs0, unsigned rs1,
                                      uint32_t offset24,
                                      unsigned pred,
                                      vbs_turing_ctrl_t ctrl) {
    vbs_turing_inst_t in = begin_inst(VBS_TURING_OP_STG, pred, ctrl);
     
    in.hi |= (uint64_t)(rs0 & 0xFFu) << RS0_SHIFT;
    in.hi |= (uint64_t)(rs1 & 0xFFu) << RS1_SHIFT;
    in.hi |= (uint64_t)(offset24 & 0xFFFFFFu) << IS0W24_SHIFT;
     

    mem_op_flags(&in);
    return in;
}

vbs_turing_inst_t vbs_turing_emit_fadd(unsigned rd, unsigned rs0,
                                       unsigned rs1, unsigned pred,
                                       vbs_turing_ctrl_t ctrl) {
    vbs_turing_inst_t in = begin_inst(VBS_TURING_OP_FADD, pred, ctrl);
    in.hi |= (uint64_t)(rd & 0xFFu) << RD_SHIFT;
    in.hi |= (uint64_t)(rs0 & 0xFFu) << RS0_SHIFT;
    in.hi |= (uint64_t)(rs1 & 0xFFu) << RS1_SHIFT;
     
    return in;
}

vbs_turing_inst_t vbs_turing_emit_mov_reg(unsigned rd, unsigned rs1,
                                          unsigned pred,
                                          vbs_turing_ctrl_t ctrl) {
    vbs_turing_inst_t in = begin_inst(VBS_TURING_OP_MOV, pred, ctrl);
    in.hi |= (uint64_t)(rd & 0xFFu) << RD_SHIFT;
    in.hi |= (uint64_t)(rs1 & 0xFFu) << RS1_SHIFT;
     
    in.lo |= 0xF00u;
    return in;
}

vbs_turing_inst_t vbs_turing_emit_mov_const(unsigned rd, unsigned bank,
                                            unsigned offset,
                                            unsigned pred,
                                            vbs_turing_ctrl_t ctrl) {
    vbs_turing_inst_t in = begin_inst(VBS_TURING_OP_MOV, pred, ctrl);
     

    apply_icr(&in, VBS_TURING_ICR_CS1);
    in.hi |= (uint64_t)(rd & 0xFFu) << RD_SHIFT;
    in.hi |= const_bits(offset, CS1_SHIFT);
    in.hi |= const_bits(bank, C34_SHIFT);
    in.lo |= 0xF00u;
    return in;
}

vbs_turing_inst_t vbs_turing_emit_isetp_ge_u32(
        unsigned pdst, unsigned rs0, unsigned rs1,
        unsigned pred, vbs_turing_ctrl_t ctrl) {
    vbs_turing_inst_t in = begin_inst(VBS_TURING_OP_ISETP, pred, ctrl);
    in.hi |= (uint64_t)(rs0 & 0xFFu) << RS0_SHIFT;
    in.hi |= (uint64_t)(rs1 & 0xFFu) << RS1_SHIFT;
     



    in.lo |= (uint64_t)0x7u << 4;
    in.lo |= (uint64_t)VBS_TURING_CMP_GE << VBS_TURING_CMP_SHIFT;
    in.lo |= (uint64_t)(pdst & 0x7u) << 17;
    in.lo |= (uint64_t)VBS_TURING_PRED_PT << 20;
    in.lo |= (uint64_t)VBS_TURING_PRED_PT << 23;
    return in;
}

vbs_turing_inst_t vbs_turing_emit_bar_sync(unsigned bar_id,
                                           unsigned pred,
                                           vbs_turing_ctrl_t ctrl) {
    vbs_turing_inst_t in = begin_inst(VBS_TURING_OP_BAR, pred, ctrl);
     

    in.hi |= (uint64_t)(bar_id & 0xFFu) << 54;
    return in;
}

vbs_turing_inst_t vbs_turing_emit_exit(unsigned pred,
                                       vbs_turing_ctrl_t ctrl) {
    vbs_turing_inst_t in = begin_inst(VBS_TURING_OP_EXIT, pred, ctrl);
     

    in.lo |= (uint64_t)VBS_TURING_PRED_PT << 23;
    return in;
}

vbs_turing_inst_t vbs_turing_emit_bra(int32_t offset, unsigned pred,
                                      vbs_turing_ctrl_t ctrl) {
    vbs_turing_inst_t in = begin_inst(VBS_TURING_OP_BRA, pred, ctrl);
    in.hi |= (uint64_t)(uint32_t)offset << RS1_SHIFT;
     

    if (offset < 0)
        in.lo |= 0x3FFFFu;
    in.lo |= (uint64_t)VBS_TURING_PRED_PT << 23;  
    return in;
}

vbs_turing_inst_t vbs_turing_emit_nop(unsigned pred,
                                      vbs_turing_ctrl_t ctrl) {
    return begin_inst(VBS_TURING_OP_NOP, pred, ctrl);
}
