 

































#ifndef VBS_ALCHEMIST_EU_H
#define VBS_ALCHEMIST_EU_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#include "vbs_alchemist_eu_opcodes.h"

 

typedef struct {
    uint32_t dw[4];
} vbs_alchemist_inst_t;

 
#define VBS_ALCHEMIST_REG_NULL 255u

 


typedef struct {
    uint8_t reg;      
    uint8_t subreg;   
    uint8_t type;     
    uint8_t vstride;  
    uint8_t width;    
    uint8_t hstride;  
} vbs_alchemist_operand_t;

 
static inline vbs_alchemist_operand_t
vbs_alchemist_op(uint8_t reg, uint8_t subreg, uint8_t type,
                 uint8_t vstride, uint8_t width, uint8_t hstride)
{
    vbs_alchemist_operand_t o;
    o.reg = reg;
    o.subreg = subreg;
    o.type = type;
    o.vstride = vstride;
    o.width = width;
    o.hstride = hstride;
    return o;
}

 

static inline vbs_alchemist_operand_t
vbs_alchemist_dst(uint8_t reg, uint8_t subreg, uint8_t type,
                  uint8_t hstride)
{
    return vbs_alchemist_op(reg, subreg, type, 0, 0, hstride);
}

 

uint16_t vbs_alchemist_direct_operand(uint8_t reg, uint8_t subreg,
                                      int is_grf);

 

uint8_t vbs_alchemist_opcode(vbs_alchemist_op_t kind, int *ok);

 

void vbs_alchemist_serialize(const vbs_alchemist_inst_t *inst,
                             uint8_t out[16]);

 




uint32_t vbs_alchemist_desc_build(uint32_t msg_len, uint32_t resp_len,
                                  uint32_t header, uint32_t msg_type,
                                  uint32_t simd_mode, uint32_t cmask,
                                  uint32_t bti);

 




uint32_t vbs_alchemist_exdesc_build(uint32_t ext_msg_len);

 
 




 

int vbs_alchemist_emit_add(vbs_alchemist_inst_t *inst, uint8_t exec_enc,
                           vbs_alchemist_operand_t dst,
                           vbs_alchemist_operand_t src0,
                           vbs_alchemist_operand_t src1);

 


int vbs_alchemist_emit_mov(vbs_alchemist_inst_t *inst, uint8_t exec_enc,
                           vbs_alchemist_operand_t dst,
                           vbs_alchemist_operand_t src0);

 


int vbs_alchemist_emit_shl_imm(vbs_alchemist_inst_t *inst,
                               uint8_t exec_enc,
                               vbs_alchemist_operand_t dst,
                               vbs_alchemist_operand_t src0,
                               uint32_t imm, uint8_t imm_type);

 

















int vbs_alchemist_emit_send(vbs_alchemist_inst_t *inst, uint8_t exec_enc,
                            uint8_t sfid, uint8_t dst_reg,
                            uint8_t src0_reg, uint8_t src1_reg,
                            uint32_t desc, uint32_t ex_desc, int eot);

 
int vbs_alchemist_emit_nop(vbs_alchemist_inst_t *inst);

 
 




int vbs_alchemist_list_line(char *buf, size_t len, uint32_t addr,
                            const vbs_alchemist_inst_t *inst,
                            const char *mnemonic, const char *operands,
                            const char *citation);

#endif  
