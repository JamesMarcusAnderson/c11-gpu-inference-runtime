 
















































#ifndef VBS_RDNA2_ASM_H
#define VBS_RDNA2_ASM_H

#include <stddef.h>
#include <stdint.h>

#include "vbs_rdna2_isa.h"

 

typedef struct {
    uint32_t dw0;
    uint32_t dw1;
    int is64;
} vbs_rdna2_inst_t;

 





#define VBS_RDNA2_INST_INVALID ((vbs_rdna2_inst_t){ 0, 0, 0 })

 
static inline size_t vbs_rdna2_inst_size(const vbs_rdna2_inst_t *inst) {
    return inst->is64 ? 8u : 4u;
}

 

size_t vbs_rdna2_inst_serialize(const vbs_rdna2_inst_t *inst,
                                uint8_t *out);

 



 

vbs_rdna2_inst_t vbs_rdna2_emit_s_endpgm(void);

 
vbs_rdna2_inst_t vbs_rdna2_emit_s_barrier(void);

 








vbs_rdna2_inst_t vbs_rdna2_emit_s_waitcnt(unsigned vmcnt,
                                          unsigned expcnt,
                                          unsigned lgkmcnt);

 











 











vbs_rdna2_inst_t vbs_rdna2_emit_s_load_dwordx(unsigned sdata,
                                              unsigned sbase_pair,
                                              int32_t offset,
                                              unsigned soffset,
                                              unsigned dwords);

 
vbs_rdna2_inst_t vbs_rdna2_emit_s_load_dwordx2(unsigned sdata,
                                               unsigned sbase_pair,
                                               int32_t offset);

 



 
vbs_rdna2_inst_t vbs_rdna2_emit_v_mov_b32(unsigned vdst,
                                          unsigned src0);

 




 

vbs_rdna2_inst_t vbs_rdna2_emit_v_add_nc_u32(unsigned vdst,
                                             unsigned src0,
                                             unsigned vsrc1);

 








 



vbs_rdna2_inst_t vbs_rdna2_emit_vop3a(vbs_rdna2_op_t kind,
                                      unsigned vdst,
                                      unsigned src0,
                                      unsigned src1,
                                      unsigned src2);

 








 




vbs_rdna2_inst_t vbs_rdna2_emit_v_add_co_u32(unsigned vdst,
                                             unsigned sdst,
                                             unsigned src0,
                                             unsigned src1,
                                             unsigned src2);

 


















 



vbs_rdna2_inst_t vbs_rdna2_emit_global_load_dword(
        unsigned vdst, unsigned addr_vgpr, unsigned saddr,
        int16_t offset);

 




vbs_rdna2_inst_t vbs_rdna2_emit_global_load_dword_addtid(
        unsigned vdst, unsigned saddr, int16_t offset);

 

vbs_rdna2_inst_t vbs_rdna2_emit_global_store_dword(
        unsigned vdata, unsigned addr_vgpr, unsigned saddr,
        int16_t offset);

 


vbs_rdna2_inst_t vbs_rdna2_emit_global_store_dword_addtid(
        unsigned vdata, unsigned saddr, int16_t offset);

#endif  
