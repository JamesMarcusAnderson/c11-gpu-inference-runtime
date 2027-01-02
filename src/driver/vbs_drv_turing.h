 

























#ifndef VBS_DRV_TURING_H
#define VBS_DRV_TURING_H

#include "vbs_drv.h"

#ifdef __cplusplus
extern "C" {
#endif

 
vbs_drv_status_t vbs_drv_turing_register(void);

 

const char *vbs_drv_turing_last_error(void);

 
 
 

 
#define VBS_DRV_TURING_COMPUTE_CLASS 0xC5C0u

 

#define VBS_DRV_TURING_DMA_COPY_CLASS 0xC5B5u

 
#define VBS_DRV_TURING_SM_MAJOR 7
#define VBS_DRV_TURING_SM_MINOR 5

 
#define VBS_DRV_TURING_VA_BITS 47

 


#define VBS_DRV_TURING_TU102_SMS 72

 

#define VBS_DRV_TURING_QMD_WORDS 64
#define VBS_DRV_TURING_QMD_BYTES (VBS_DRV_TURING_QMD_WORDS * 4)

 

#define VBS_DRV_TURING_QMD_VERSION       3u  
#define VBS_DRV_TURING_QMD_MAJOR_VERSION 2u  
#define VBS_DRV_TURING_SASS_VERSION      0x75u  

 


#define VBS_DRV_TURING_QMD_MAX_VA (1ULL << 40)

 
 
 
 

#define VBS_DRV_TURING_MTHD_SET_OBJECT                 0x0000u
#define VBS_DRV_TURING_MTHD_NO_OPERATION               0x0100u
#define VBS_DRV_TURING_MTHD_WAIT_FOR_IDLE              0x0110u
#define VBS_DRV_TURING_MTHD_LAUNCH_DMA                 0x01b0u
#define VBS_DRV_TURING_MTHD_INVALIDATE_SHADER_CACHES   0x021cu
#define VBS_DRV_TURING_MTHD_SET_QMD_VERSION            0x0288u
#define VBS_DRV_TURING_MTHD_CHECK_QMD_VERSION          0x0290u
#define VBS_DRV_TURING_MTHD_SET_SHADER_SHARED_MEM_WIN_A 0x02a0u
#define VBS_DRV_TURING_MTHD_SET_SHADER_SHARED_MEM_WIN_B 0x02a4u
#define VBS_DRV_TURING_MTHD_SEND_PCAS_A                0x02b4u
#define VBS_DRV_TURING_MTHD_SEND_PCAS_B                0x02b8u
#define VBS_DRV_TURING_MTHD_SEND_SIGNALING_PCAS_B      0x02bcu
#define VBS_DRV_TURING_MTHD_SET_SPA_VERSION            0x0310u
#define VBS_DRV_TURING_MTHD_SET_INLINE_QMD_ADDR_A      0x0318u
#define VBS_DRV_TURING_MTHD_SET_INLINE_QMD_ADDR_B      0x031cu
#define VBS_DRV_TURING_MTHD_LOAD_INLINE_QMD_DATA_BASE  0x0320u  
#define VBS_DRV_TURING_MTHD_SET_SHADER_LOCAL_MEM_A     0x0790u
#define VBS_DRV_TURING_MTHD_SET_SHADER_LOCAL_MEM_B     0x0794u
#define VBS_DRV_TURING_MTHD_SET_SHADER_LOCAL_MEM_WIN_A 0x07b0u
#define VBS_DRV_TURING_MTHD_SET_SHADER_LOCAL_MEM_WIN_B 0x07b4u
#define VBS_DRV_TURING_MTHD_SET_SHADER_CACHE_CONTROL   0x0d94u
#define VBS_DRV_TURING_MTHD_SET_SM_TIMEOUT_INTERVAL    0x0de4u
#define VBS_DRV_TURING_MTHD_SET_REPORT_SEMAPHORE_A     0x1b00u
#define VBS_DRV_TURING_MTHD_SET_REPORT_SEMAPHORE_B     0x1b04u
#define VBS_DRV_TURING_MTHD_SET_REPORT_SEMAPHORE_C     0x1b08u
#define VBS_DRV_TURING_MTHD_SET_REPORT_SEMAPHORE_D     0x1b0cu
#define VBS_DRV_TURING_MTHD_SET_TRAP_HANDLER_A         0x25f8u
#define VBS_DRV_TURING_MTHD_SET_TRAP_HANDLER_B         0x25fcu

 

#define VBS_DRV_TURING_PCAS_LAUNCH 0x3u

 


#define VBS_DRV_TURING_SET_OBJECT_PARAM(class_id, engine_id) \
    (((uint32_t)(class_id) & 0xffffu) | (((uint32_t)(engine_id) & 0x1fu) << 16))

 
 
 

typedef struct {
    uint32_t w[VBS_DRV_TURING_QMD_WORDS];
} vbs_drv_turing_qmd_t;

 

void vbs_drv_turing_qmd_zero(vbs_drv_turing_qmd_t *qmd);

 




vbs_drv_status_t vbs_drv_turing_qmd_set_program(vbs_drv_turing_qmd_t *qmd,
                                                uint64_t code_va,
                                                uint32_t code_size);

 
vbs_drv_status_t vbs_drv_turing_qmd_set_grid(vbs_drv_turing_qmd_t *qmd,
                                             uint32_t gx, uint32_t gy,
                                             uint32_t gz);

 
vbs_drv_status_t vbs_drv_turing_qmd_set_block(vbs_drv_turing_qmd_t *qmd,
                                              uint32_t bx, uint32_t by,
                                              uint32_t bz);

 



vbs_drv_status_t vbs_drv_turing_qmd_set_resources(vbs_drv_turing_qmd_t *qmd,
                                                  uint32_t regs,
                                                  uint32_t shared_bytes,
                                                  uint32_t barriers);

 


vbs_drv_status_t vbs_drv_turing_qmd_set_const_buf(vbs_drv_turing_qmd_t *qmd,
                                                  unsigned idx, uint64_t va,
                                                  uint32_t size_bytes);

 


vbs_drv_status_t vbs_drv_turing_qmd_set_release(vbs_drv_turing_qmd_t *qmd,
                                                unsigned which, uint64_t va,
                                                uint32_t payload);

 



void vbs_drv_turing_qmd_invalidate_caches(vbs_drv_turing_qmd_t *qmd);

 



vbs_drv_status_t vbs_drv_turing_qmd_build(const vbs_drv_launch_desc_t *desc,
                                          vbs_drv_turing_qmd_t *qmd);

 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 

 


uint32_t vbs_drv_turing_pb_hdr_incr(uint32_t subchan, uint32_t method,
                                    uint32_t count);

 

uint32_t vbs_drv_turing_pb_hdr_nonincr(uint32_t subchan, uint32_t method,
                                       uint32_t count);

 
vbs_drv_status_t vbs_drv_turing_pb_emit_method1(vbs_drv_cmdbuf_t *cb,
                                                uint32_t subchan,
                                                uint32_t method,
                                                uint32_t value);

 

vbs_drv_status_t vbs_drv_turing_pb_emit_methods(vbs_drv_cmdbuf_t *cb,
                                                uint32_t subchan,
                                                uint32_t first_method,
                                                const uint32_t *values,
                                                uint32_t count);

 
vbs_drv_status_t vbs_drv_turing_pb_emit_nop(vbs_drv_cmdbuf_t *cb,
                                            uint32_t subchan);

 
vbs_drv_status_t vbs_drv_turing_pb_emit_wait_idle(vbs_drv_cmdbuf_t *cb,
                                                  uint32_t subchan);

 

vbs_drv_status_t vbs_drv_turing_pb_emit_invalidate_caches(vbs_drv_cmdbuf_t *cb,
                                                          uint32_t subchan);

 



vbs_drv_status_t vbs_drv_turing_pb_emit_inline_qmd(vbs_drv_cmdbuf_t *cb,
                                                   uint32_t subchan,
                                                   uint64_t qmd_va,
                                                   const vbs_drv_turing_qmd_t *qmd);

 



vbs_drv_status_t vbs_drv_turing_pb_emit_launch(vbs_drv_cmdbuf_t *cb,
                                               uint32_t subchan,
                                               uint64_t qmd_va);

 



vbs_drv_status_t vbs_drv_turing_pb_emit_set_qmd_version(vbs_drv_cmdbuf_t *cb,
                                                        uint32_t subchan,
                                                        uint32_t value);

 


vbs_drv_status_t vbs_drv_turing_pb_emit_report_semaphore(vbs_drv_cmdbuf_t *cb,
                                                         uint32_t subchan,
                                                         uint64_t addr,
                                                         uint32_t payload,
                                                         uint32_t control);

 




vbs_drv_status_t vbs_drv_turing_pb_emit_launch_sequence(vbs_drv_cmdbuf_t *cb,
                                                        uint32_t subchan,
                                                        uint64_t qmd_va,
                                                        const vbs_drv_turing_qmd_t *qmd);

#ifdef __cplusplus
}
#endif

#endif  
