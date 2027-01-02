 


































#ifndef VBS_DRV_ALCHEMIST_H
#define VBS_DRV_ALCHEMIST_H

#include "vbs_drv.h"

#ifdef __cplusplus
extern "C" {
#endif

 
vbs_drv_status_t vbs_drv_alchemist_register(void);

 

const char *vbs_drv_alchemist_last_error(void);

 
 
 

 
#define VBS_DRV_ALCHEMIST_PCI_VENDOR 0x8086u

 




#define VBS_DRV_ALCHEMIST_VA_BITS 48

 


#define VBS_DRV_ALCHEMIST_G10_EUS 512

 




#define VBS_DRV_ALCHEMIST_SIMD 16

 



#define VBS_DRV_ALCHEMIST_MAX_THREADS 64

 

#define VBS_DRV_ALCHEMIST_MAX_LWS 1024

 

#define VBS_DRV_ALCHEMIST_MAX_SLM_BYTES (64u * 1024u)

 
 
 

 
#define VBS_DRV_ALCHEMIST_MI_NOOP 0x00000000u

 
#define VBS_DRV_ALCHEMIST_MI_BATCH_BUFFER_END 0x05000000u

 

#define VBS_DRV_ALCHEMIST_MI_BATCH_BUFFER_START_PPGTT 0x18800101u

 

#define VBS_DRV_ALCHEMIST_MI_STORE_DATA_IMM 0x10000000u

 

#define VBS_DRV_ALCHEMIST_MI_FLUSH_DW 0x13000000u

 
#define VBS_DRV_ALCHEMIST_MI_SEMAPHORE_WAIT 0x0E000000u

 
#define VBS_DRV_ALCHEMIST_MI_ATOMIC 0x17800000u

 



#define VBS_DRV_ALCHEMIST_PIPELINE_SELECT_GPGPU 0x69040302u

 
#define VBS_DRV_ALCHEMIST_STATE_BASE_ADDRESS_DW0 0x61010014u
#define VBS_DRV_ALCHEMIST_STATE_BASE_ADDRESS_WORDS 22

 


#define VBS_DRV_ALCHEMIST_STATE_SIP_DW0 0x61020001u

 

#define VBS_DRV_ALCHEMIST_BINDING_TABLE_POOL_ALLOC_DW0 0x79190002u
#define VBS_DRV_ALCHEMIST_BINDING_TABLE_POOL_ALLOC_WORDS 4

 
#define VBS_DRV_ALCHEMIST_PIPE_CONTROL_DW0 0x7A000004u
#define VBS_DRV_ALCHEMIST_PIPE_CONTROL_WORDS 6

 
#define VBS_DRV_ALCHEMIST_PC_HDC_FLUSH      (1u << 9)   
#define VBS_DRV_ALCHEMIST_PC_UNTYPED_L1_FLUSH (1u << 11)  

 
#define VBS_DRV_ALCHEMIST_PC_CS_STALL       (1u << 20)  
#define VBS_DRV_ALCHEMIST_PC_IC_INVALIDATE  (1u << 11)  

 
#define VBS_DRV_ALCHEMIST_COMPUTE_WALKER_DW0 0x72080025u
#define VBS_DRV_ALCHEMIST_COMPUTE_WALKER_WORDS 39

 
 
 

 

#define VBS_DRV_ALCHEMIST_IFACE_DESC_WORDS 8

typedef struct {
    uint32_t w[VBS_DRV_ALCHEMIST_IFACE_DESC_WORDS];
} vbs_drv_alchemist_iface_desc_t;

 

#define VBS_DRV_ALCHEMIST_SURFACE_STATE_WORDS 16
#define VBS_DRV_ALCHEMIST_SURFACE_STATE_BYTES \
    (VBS_DRV_ALCHEMIST_SURFACE_STATE_WORDS * 4)

typedef struct {
    uint32_t w[VBS_DRV_ALCHEMIST_SURFACE_STATE_WORDS];
} vbs_drv_alchemist_surface_state_t;

 

#define VBS_DRV_ALCHEMIST_POSTSYNC_WORDS 5

 





#define VBS_DRV_ALCHEMIST_STATE_BINDING_TABLE_OFF 0x0000u
#define VBS_DRV_ALCHEMIST_STATE_SURFACE_OFF       0x1000u
#define VBS_DRV_ALCHEMIST_STATE_BYTES             0x2000u

 
 
 

 
vbs_drv_status_t vbs_drv_alchemist_emit_noop(vbs_drv_cmdbuf_t *cb);

 

vbs_drv_status_t vbs_drv_alchemist_emit_batch_end(vbs_drv_cmdbuf_t *cb);

 


vbs_drv_status_t vbs_drv_alchemist_emit_pipeline_select_gpgpu(
    vbs_drv_cmdbuf_t *cb);

 
 
 
 

 
 
 
 
 
 
 
 
 


 

vbs_drv_status_t vbs_drv_alchemist_emit_state_base_address(
    vbs_drv_cmdbuf_t *cb,
    uint64_t general_base, uint32_t general_size,
    uint64_t surface_base,
    uint64_t instr_base, uint32_t instr_size);

 
 
 
 



 

vbs_drv_status_t vbs_drv_alchemist_emit_binding_table_pool(
    vbs_drv_cmdbuf_t *cb, uint64_t pool_base, uint32_t pool_size);

 
 
 
 

 
 
 
 

 


 

vbs_drv_status_t vbs_drv_alchemist_emit_pipe_control_ic_invalidate(
    vbs_drv_cmdbuf_t *cb);
vbs_drv_status_t vbs_drv_alchemist_emit_pipe_control_flush(
    vbs_drv_cmdbuf_t *cb);

 
 
 

typedef struct {
     



    uint32_t kernel_start_offset;
     


    uint32_t binding_table_offset;
     

    uint32_t slm_bytes;
     
    uint32_t barrier_count;
     

    uint32_t thread_count;
} vbs_drv_alchemist_iface_params_t;

 





vbs_drv_status_t vbs_drv_alchemist_iface_build(
    const vbs_drv_alchemist_iface_params_t *p,
    vbs_drv_alchemist_iface_desc_t *out);

 
 
 

 










vbs_drv_status_t vbs_drv_alchemist_surface_build(
    uint64_t base_va, uint32_t size_bytes,
    vbs_drv_alchemist_surface_state_t *out);

 



uint32_t vbs_drv_alchemist_binding_entry(uint32_t surface_state_offset);

 
 
 

typedef struct {
    uint32_t grid_x, grid_y, grid_z;
    uint32_t block_x, block_y, block_z;
     


    vbs_drv_alchemist_iface_desc_t iface;
     





    bool     use_semaphore;
    uint64_t sem_va;
    uint32_t sem_payload;
} vbs_drv_alchemist_walker_params_t;

 





















vbs_drv_status_t vbs_drv_alchemist_emit_walker(
    vbs_drv_cmdbuf_t *cb, const vbs_drv_alchemist_walker_params_t *p);

 
 
 
 
 
 
 
 
 
 
 








 

typedef struct {
    uint64_t code_va;      
    uint32_t code_offset;  
    uint32_t code_size;    
    uint64_t state_va;     
    uint32_t const_count;  
    uint32_t grid_x, grid_y, grid_z;
    uint32_t block_x, block_y, block_z;
    uint32_t slm_bytes;
    uint32_t barrier_count;
    bool     use_semaphore;
    uint64_t sem_va;
    uint32_t sem_payload;
} vbs_drv_alchemist_launch_params_t;

vbs_drv_status_t vbs_drv_alchemist_emit_launch_sequence(
    vbs_drv_cmdbuf_t *cb, const vbs_drv_alchemist_launch_params_t *p);

#ifdef __cplusplus
}
#endif

#endif  
