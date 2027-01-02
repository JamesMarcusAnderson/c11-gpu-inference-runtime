 








































#ifndef VBS_DRV_RDNA2_H
#define VBS_DRV_RDNA2_H

#include "vbs_drv.h"

#ifdef __cplusplus
extern "C" {
#endif

 
vbs_drv_status_t vbs_drv_rdna2_register(void);

 

const char *vbs_drv_rdna2_last_error(void);

 
 
 

 

#define VBS_DRV_RDNA2_FAMILY_NV 143u

 


#define VBS_DRV_RDNA2_GC_MAJOR 10u
#define VBS_DRV_RDNA2_GC_MINOR 3u

 


#define VBS_DRV_RDNA2_WAVEFRONT_SIZE 64u

 

#define VBS_DRV_RDNA2_MAX_LDS_BYTES 65536u

 
 
 
 
 
 
 
 
 
 
 
 

#define VBS_DRV_RDNA2_SEG0_BASE 0x1260u  
#define VBS_DRV_RDNA2_SEG1_BASE 0xA000u  
#define VBS_DRV_RDNA2_SEG2_BASE 0x1C000u  

 


#define VBS_DRV_RDNA2_CONFIG_REG_BASE 0x2000u
#define VBS_DRV_RDNA2_SH_REG_BASE     0x2C00u
#define VBS_DRV_RDNA2_CONTEXT_REG_BASE 0xA000u
#define VBS_DRV_RDNA2_UCONFIG_REG_BASE 0xC000u

 

uint32_t vbs_drv_rdna2_cp_addr(uint32_t mm);

 









uint32_t vbs_drv_rdna2_sh_reg_offset(uint32_t cp_addr);

 
 
 
 
 
 
 
 
 
 
 
 
 

#define VBS_DRV_RDNA2_MM_DISPATCH_INITIATOR 0x1BA0u
#define VBS_DRV_RDNA2_MM_DIM_X              0x1BA1u  
#define VBS_DRV_RDNA2_MM_DIM_Y              0x1BA2u  
#define VBS_DRV_RDNA2_MM_DIM_Z              0x1BA3u  
#define VBS_DRV_RDNA2_MM_START_X            0x1BA4u
#define VBS_DRV_RDNA2_MM_START_Y            0x1BA5u
#define VBS_DRV_RDNA2_MM_START_Z            0x1BA6u
#define VBS_DRV_RDNA2_MM_NUM_THREAD_X       0x1BA7u
#define VBS_DRV_RDNA2_MM_NUM_THREAD_Y       0x1BA8u
#define VBS_DRV_RDNA2_MM_NUM_THREAD_Z       0x1BA9u
#define VBS_DRV_RDNA2_MM_PGM_LO             0x1BACu
#define VBS_DRV_RDNA2_MM_PGM_HI             0x1BADu
#define VBS_DRV_RDNA2_MM_SCRATCH_BASE_LO    0x1BB0u
#define VBS_DRV_RDNA2_MM_SCRATCH_BASE_HI    0x1BB1u
#define VBS_DRV_RDNA2_MM_PGM_RSRC1          0x1BB2u
#define VBS_DRV_RDNA2_MM_PGM_RSRC2          0x1BB3u
#define VBS_DRV_RDNA2_MM_RESOURCE_LIMITS    0x1BB5u
#define VBS_DRV_RDNA2_MM_STATIC_TM_SE0      0x1BB6u
#define VBS_DRV_RDNA2_MM_STATIC_TM_SE1      0x1BB7u
#define VBS_DRV_RDNA2_MM_TMPRING_SIZE       0x1BB8u
#define VBS_DRV_RDNA2_MM_RESTART_X          0x1BBBu
#define VBS_DRV_RDNA2_MM_RESTART_Y          0x1BBCu
#define VBS_DRV_RDNA2_MM_RESTART_Z          0x1BBDu
#define VBS_DRV_RDNA2_MM_THREAD_TRACE_EN    0x1BBEu
#define VBS_DRV_RDNA2_MM_DISPATCH_ID        0x1BC0u
#define VBS_DRV_RDNA2_MM_PGM_RSRC3          0x1BC8u
#define VBS_DRV_RDNA2_MM_USER_DATA_0        0x1BE0u  
#define VBS_DRV_RDNA2_MM_DISPATCH_TUNNEL    0x1C1Du  
#define VBS_DRV_RDNA2_MM_DISPATCH_END       0x1C1Eu  

 
#define VBS_DRV_RDNA2_USER_DATA_COUNT 16u

 
 
 

 
#define VBS_DRV_RDNA2_INITIATOR_COMPUTE_EN (1u << 0)
 
#define VBS_DRV_RDNA2_INITIATOR_W32_EN (1u << 15)

 



 
 
 

 

#define VBS_DRV_RDNA2_RSRC1_VGPRS_SHIFT 0u
#define VBS_DRV_RDNA2_RSRC1_VGPRS_MASK  0x3Fu

 

#define VBS_DRV_RDNA2_RSRC2_SCRATCH_EN (1u << 0)
#define VBS_DRV_RDNA2_RSRC2_USER_SGPR_SHIFT 1u
#define VBS_DRV_RDNA2_RSRC2_USER_SGPR_MASK  0x1Fu
#define VBS_DRV_RDNA2_RSRC2_LDS_SIZE_SHIFT 15u
#define VBS_DRV_RDNA2_RSRC2_LDS_SIZE_MASK  0x1FFu

 
#define VBS_DRV_RDNA2_RSRC3_SHARED_VGPR_MASK 0xFu

 

#define VBS_DRV_RDNA2_NUM_THREAD_FULL_MASK 0xFFFFu

 

#define VBS_DRV_RDNA2_CODE_ENTRY_ALIGN 256u

 


uint32_t vbs_drv_rdna2_vgprs_field(uint32_t vgprs_used, bool wave32);

 




uint32_t vbs_drv_rdna2_pgm_rsrc1(uint32_t vgprs_used, bool wave32);

 






uint32_t vbs_drv_rdna2_pgm_rsrc2(uint32_t user_sgpr_count,
                               uint32_t lds_bytes, bool scratch_en,
                               bool *ok);

 
 
 

 
#define VBS_DRV_RDNA2_PM4_NOP                0x10u
#define VBS_DRV_RDNA2_PM4_SET_BASE           0x11u
#define VBS_DRV_RDNA2_PM4_CLEAR_STATE        0x12u
#define VBS_DRV_RDNA2_PM4_DISPATCH_DIRECT    0x15u
#define VBS_DRV_RDNA2_PM4_DISPATCH_INDIRECT  0x16u
#define VBS_DRV_RDNA2_PM4_CONTEXT_CONTROL    0x28u
#define VBS_DRV_RDNA2_PM4_PREABLE_CNTL       0x4Au
#define VBS_DRV_RDNA2_PM4_WRITE_DATA         0x37u
#define VBS_DRV_RDNA2_PM4_WAIT_REG_MEM       0x3Cu
 



#define VBS_DRV_RDNA2_PM4_COPY_DATA          0x40u
#define VBS_DRV_RDNA2_PM4_CP_DMA             0x41u
#define VBS_DRV_RDNA2_PM4_EVENT_WRITE        0x46u
#define VBS_DRV_RDNA2_PM4_EVENT_WRITE_EOP    0x47u
#define VBS_DRV_RDNA2_PM4_RELEASE_MEM        0x49u
#define VBS_DRV_RDNA2_PM4_DMA_DATA           0x50u
#define VBS_DRV_RDNA2_PM4_ACQUIRE_MEM        0x58u
#define VBS_DRV_RDNA2_PM4_LOAD_SH_REG        0x5Fu
#define VBS_DRV_RDNA2_PM4_LOAD_CONFIG_REG    0x60u
#define VBS_DRV_RDNA2_PM4_LOAD_CONTEXT_REG   0x61u
#define VBS_DRV_RDNA2_PM4_SET_CONFIG_REG     0x68u
#define VBS_DRV_RDNA2_PM4_SET_CONTEXT_REG    0x69u
#define VBS_DRV_RDNA2_PM4_SET_SH_REG         0x76u
#define VBS_DRV_RDNA2_PM4_SET_SH_REG_OFFSET  0x77u
#define VBS_DRV_RDNA2_PM4_SET_UCONFIG_REG    0x79u
#define VBS_DRV_RDNA2_PM4_SET_SH_REG_INDEX   0x9Bu

 

#define VBS_DRV_RDNA2_PM4_TYPE2_FILLER 0x80000000u

 





uint32_t vbs_drv_rdna2_pm4_hdr(uint32_t opcode, uint32_t body_dwords,
                             bool shader_type);

 





vbs_drv_status_t vbs_drv_rdna2_pm4_set_sh_reg(vbs_drv_cmdbuf_t *cb,
                                            uint32_t sh_offset,
                                            const uint32_t *values,
                                            uint32_t count);

 





vbs_drv_status_t vbs_drv_rdna2_pm4_dispatch_direct(vbs_drv_cmdbuf_t *cb,
                                                 uint32_t dim_x,
                                                 uint32_t dim_y,
                                                 uint32_t dim_z,
                                                 uint32_t initiator);

 
vbs_drv_status_t vbs_drv_rdna2_pm4_nop(vbs_drv_cmdbuf_t *cb);

 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 

vbs_drv_status_t vbs_drv_rdna2_build_launch_ib(
    const vbs_drv_launch_desc_t *desc, vbs_drv_cmdbuf_t *cb);

#ifdef __cplusplus
}
#endif

#endif  
