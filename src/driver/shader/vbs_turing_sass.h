 



























#ifndef VBS_TURING_SASS_H
#define VBS_TURING_SASS_H

#include <stddef.h>
#include <stdint.h>

#include "vbs_turing_sass_opcodes.h"

 

typedef struct {
    uint64_t hi;
    uint64_t lo;
} vbs_turing_inst_t;

 










typedef struct {
    unsigned stall;
    unsigned yield;
    unsigned wrtdb;
    unsigned readb;
    unsigned watdb;
} vbs_turing_ctrl_t;

 

#define VBS_TURING_CTRL_DEFAULT ((vbs_turing_ctrl_t){ 1, 1, 7, 7, 0 })

 

uint64_t vbs_turing_ctrl_pack(vbs_turing_ctrl_t ctrl);

 


uint16_t vbs_turing_opcode(vbs_turing_op_t kind, int *ok);

 


void vbs_turing_sass_serialize(const vbs_turing_inst_t *inst,
                               uint8_t out[16]);

 
 


 


vbs_turing_inst_t vbs_turing_emit_ldc(unsigned rd, unsigned bank,
                                      unsigned offset, int is64,
                                      unsigned pred,
                                      vbs_turing_ctrl_t ctrl);

 

vbs_turing_inst_t vbs_turing_emit_s2r(unsigned rd, unsigned sr,
                                      unsigned pred,
                                      vbs_turing_ctrl_t ctrl);

 

vbs_turing_inst_t vbs_turing_emit_imad(unsigned rd, unsigned rs0,
                                       unsigned rs1, unsigned rs2,
                                       unsigned pred,
                                       vbs_turing_ctrl_t ctrl);

 


vbs_turing_inst_t vbs_turing_emit_imad_wide_imm(
        unsigned rd, unsigned rs0, uint32_t imm, unsigned rs2,
        unsigned pred, vbs_turing_ctrl_t ctrl);

 
vbs_turing_inst_t vbs_turing_emit_iadd3(unsigned rd, unsigned rs0,
                                        unsigned rs1, unsigned rs2,
                                        unsigned pred,
                                        vbs_turing_ctrl_t ctrl);

 

vbs_turing_inst_t vbs_turing_emit_iadd3_imm(
        unsigned rd, unsigned rs0, uint32_t imm, unsigned rs2,
        unsigned pred, vbs_turing_ctrl_t ctrl);

 



vbs_turing_inst_t vbs_turing_emit_ldg(unsigned rd, unsigned rs0,
                                      uint32_t offset24,
                                      unsigned pred,
                                      vbs_turing_ctrl_t ctrl);

 
vbs_turing_inst_t vbs_turing_emit_stg(unsigned rs0, unsigned rs1,
                                      uint32_t offset24,
                                      unsigned pred,
                                      vbs_turing_ctrl_t ctrl);

 
vbs_turing_inst_t vbs_turing_emit_fadd(unsigned rd, unsigned rs0,
                                       unsigned rs1, unsigned pred,
                                       vbs_turing_ctrl_t ctrl);

 
vbs_turing_inst_t vbs_turing_emit_mov_reg(unsigned rd, unsigned rs1,
                                          unsigned pred,
                                          vbs_turing_ctrl_t ctrl);

 

vbs_turing_inst_t vbs_turing_emit_mov_const(unsigned rd, unsigned bank,
                                            unsigned offset,
                                            unsigned pred,
                                            vbs_turing_ctrl_t ctrl);

 


vbs_turing_inst_t vbs_turing_emit_isetp_ge_u32(
        unsigned pdst, unsigned rs0, unsigned rs1,
        unsigned pred, vbs_turing_ctrl_t ctrl);

 


vbs_turing_inst_t vbs_turing_emit_bar_sync(unsigned bar_id,
                                           unsigned pred,
                                           vbs_turing_ctrl_t ctrl);

 

vbs_turing_inst_t vbs_turing_emit_exit(unsigned pred,
                                       vbs_turing_ctrl_t ctrl);

 

vbs_turing_inst_t vbs_turing_emit_bra(int32_t offset, unsigned pred,
                                      vbs_turing_ctrl_t ctrl);

 
vbs_turing_inst_t vbs_turing_emit_nop(unsigned pred,
                                      vbs_turing_ctrl_t ctrl);

#endif  
