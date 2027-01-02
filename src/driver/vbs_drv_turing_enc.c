 











#include "vbs_drv_turing.h"

#include <string.h>

 
 
 

 
static void set_field(uint32_t *w, unsigned lo, unsigned hi, uint32_t v) {
    uint32_t mask = (hi - lo + 1) >= 32
        ? 0xffffffffu
        : (((1u << (hi - lo + 1)) - 1u) << lo);
    *w = (*w & ~mask) | ((v << lo) & mask);
}

 
 
 
 
 
 

void vbs_drv_turing_qmd_zero(vbs_drv_turing_qmd_t *qmd) {
    if (!qmd) return;
    memset(qmd, 0, sizeof(*qmd));
     
     
     
    set_field(&qmd->w[18], 0, 3, VBS_DRV_TURING_QMD_VERSION);
    set_field(&qmd->w[18], 4, 7, VBS_DRV_TURING_QMD_MAJOR_VERSION);
     
     
    set_field(&qmd->w[31], 24, 31, VBS_DRV_TURING_SASS_VERSION);
     
     
    set_field(&qmd->w[4], 6, 6, 1);
     
     
}

vbs_drv_status_t vbs_drv_turing_qmd_set_program(vbs_drv_turing_qmd_t *qmd,
                                                uint64_t code_va,
                                                uint32_t code_size) {
    if (!qmd || code_va == 0 || code_size == 0)
        return VBS_DRV_ERR_INVALID_ARG;
    if (code_va >= (1ULL << VBS_DRV_TURING_VA_BITS))
        return VBS_DRV_ERR_INVALID_ARG;  
     
     
    qmd->w[48] = (uint32_t)(code_va & 0xffffffffu);
    set_field(&qmd->w[49], 0, 16, (uint32_t)(code_va >> 32) & 0x1ffffu);
     
     
     
    uint64_t shifted = code_va >> 8;
    qmd->w[8] = (uint32_t)(shifted & 0xffffffffu);
    set_field(&qmd->w[31], 0, 8, (uint32_t)(shifted >> 32) & 0x1ffu);
     
     
     
     
     
     
    (void)code_size;
    return VBS_DRV_OK;
}

vbs_drv_status_t vbs_drv_turing_qmd_set_grid(vbs_drv_turing_qmd_t *qmd,
                                             uint32_t gx, uint32_t gy,
                                             uint32_t gz) {
    if (!qmd || gx == 0 || gy == 0 || gz == 0)
        return VBS_DRV_ERR_INVALID_ARG;
     
     
    if (gy > 0xffffu || gz > 0xffffu) return VBS_DRV_ERR_INVALID_ARG;
    qmd->w[12] = gx;
    set_field(&qmd->w[13], 0, 15, gy);
    set_field(&qmd->w[14], 0, 15, gz);
    return VBS_DRV_OK;
}

vbs_drv_status_t vbs_drv_turing_qmd_set_block(vbs_drv_turing_qmd_t *qmd,
                                              uint32_t bx, uint32_t by,
                                              uint32_t bz) {
    if (!qmd || bx == 0 || by == 0 || bz == 0)
        return VBS_DRV_ERR_INVALID_ARG;
     
     
    if (bx > 0xffffu || by > 0xffffu || bz > 0xffffu)
        return VBS_DRV_ERR_INVALID_ARG;
    set_field(&qmd->w[18], 16, 31, bx);
    set_field(&qmd->w[19], 0, 15, by);
    set_field(&qmd->w[19], 16, 31, bz);
    return VBS_DRV_OK;
}

vbs_drv_status_t vbs_drv_turing_qmd_set_resources(vbs_drv_turing_qmd_t *qmd,
                                                  uint32_t regs,
                                                  uint32_t shared_bytes,
                                                  uint32_t barriers) {
    if (!qmd || regs == 0 || regs > 255)
        return VBS_DRV_ERR_INVALID_ARG;
     
    if (shared_bytes > 0x3ffffu) return VBS_DRV_ERR_INVALID_ARG;
     
    if (barriers > 31) return VBS_DRV_ERR_INVALID_ARG;
     
     
    set_field(&qmd->w[30], 24, 31, regs);
    set_field(&qmd->w[20], 8, 16, regs);
    set_field(&qmd->w[17], 0, 17, shared_bytes);
    set_field(&qmd->w[29], 27, 31, barriers);
     
     
     
    return VBS_DRV_OK;
}

vbs_drv_status_t vbs_drv_turing_qmd_set_const_buf(vbs_drv_turing_qmd_t *qmd,
                                                  unsigned idx, uint64_t va,
                                                  uint32_t size_bytes) {
    if (!qmd || idx >= VBS_DRV_MAX_CONST_BUFFERS || va == 0 ||
        size_bytes == 0)
        return VBS_DRV_ERR_INVALID_ARG;
     
     
     
    if ((size_bytes & 0xfu) != 0 || size_bytes > (128u * 1024u))
        return VBS_DRV_ERR_INVALID_ARG;
    if (va >= (1ULL << VBS_DRV_TURING_VA_BITS))
        return VBS_DRV_ERR_INVALID_ARG;
     
    set_field(&qmd->w[20], idx, idx, 1);
     
     
     
     
    uint32_t lo_word = 32 + idx * 2;
    uint32_t hi_word = 33 + idx * 2;
    qmd->w[lo_word] = (uint32_t)(va & 0xffffffffu);
    set_field(&qmd->w[hi_word], 0, 16, (uint32_t)(va >> 32) & 0x1ffffu);
    set_field(&qmd->w[hi_word], 18, 18, 1);
    set_field(&qmd->w[hi_word], 19, 31, size_bytes >> 4);
    return VBS_DRV_OK;
}

vbs_drv_status_t vbs_drv_turing_qmd_set_release(vbs_drv_turing_qmd_t *qmd,
                                                unsigned which, uint64_t va,
                                                uint32_t payload) {
    if (!qmd || which > 1 || va == 0) return VBS_DRV_ERR_INVALID_ARG;
    if (va >= (1ULL << VBS_DRV_TURING_VA_BITS))
        return VBS_DRV_ERR_INVALID_ARG;
     
     
     
     
     
     
     
     
    uint32_t base = (which == 0) ? 23 : 26;
    qmd->w[base] = (uint32_t)(va & 0xffffffffu);
    set_field(&qmd->w[base + 1], 0, 7, (uint32_t)(va >> 32) & 0xffu);
    qmd->w[base + 2] = payload;
     
     
    set_field(&qmd->w[4], 10 + which, 10 + which, 1);
    return VBS_DRV_OK;
}

void vbs_drv_turing_qmd_invalidate_caches(vbs_drv_turing_qmd_t *qmd) {
    if (!qmd) return;
     












    set_field(&qmd->w[5], 30, 30, 1);  
    set_field(&qmd->w[5], 31, 31, 1);  
}

vbs_drv_status_t vbs_drv_turing_qmd_build(const vbs_drv_launch_desc_t *desc,
                                          vbs_drv_turing_qmd_t *qmd) {
    if (!qmd) return VBS_DRV_ERR_INVALID_ARG;
     



    vbs_drv_status_t vst = vbs_drv_validate_launch_desc(desc);
    if (vst != VBS_DRV_OK) return vst;
    vst = vbs_drv_validate_launch_semaphore(desc);
    if (vst != VBS_DRV_OK) return vst;
    vbs_drv_turing_qmd_zero(qmd);
    vbs_drv_status_t st;
    st = vbs_drv_turing_qmd_set_program(qmd,
                                        desc->code->gpu_va + desc->code_offset,
                                        desc->code_size);
    if (st != VBS_DRV_OK) return st;
    st = vbs_drv_turing_qmd_set_grid(qmd, desc->grid_x, desc->grid_y,
                                     desc->grid_z);
    if (st != VBS_DRV_OK) return st;
    st = vbs_drv_turing_qmd_set_block(qmd, desc->block_x, desc->block_y,
                                      desc->block_z);
    if (st != VBS_DRV_OK) return st;
    st = vbs_drv_turing_qmd_set_resources(qmd, desc->register_count,
                                          desc->shared_mem_bytes,
                                          desc->barrier_count);
    if (st != VBS_DRV_OK) return st;
    for (uint32_t i = 0; i < desc->const_buf_count; i++) {
        st = vbs_drv_turing_qmd_set_const_buf(qmd, i,
                                              desc->const_bufs[i]->gpu_va,
                                              (uint32_t)desc->const_bufs[i]->size);
        if (st != VBS_DRV_OK) return st;
    }
    if (desc->use_semaphore) {
        st = vbs_drv_turing_qmd_set_release(qmd, 0,
                                            desc->sem_buf->gpu_va + desc->sem_offset,
                                            desc->sem_payload);
        if (st != VBS_DRV_OK) return st;
    }
     
     
     
     
    vbs_drv_turing_qmd_invalidate_caches(qmd);
     
     
     
     
     
     
     
    return VBS_DRV_OK;
}

 
 
 
 
 
 
 
 
 
 
 
 

#define VBS_DRV_TURING_PB_OP_INCR    0x00000000u  
#define VBS_DRV_TURING_PB_OP_NONINCR 0x40000000u  

static uint32_t pb_header(uint32_t op, uint32_t subchan, uint32_t method,
                          uint32_t count) {
    return op | ((count & 0x7ffu) << 18) | ((subchan & 0x7u) << 13) |
           ((method >> 2) & 0x7ffu);
}

uint32_t vbs_drv_turing_pb_hdr_incr(uint32_t subchan, uint32_t method,
                                    uint32_t count) {
    return pb_header(VBS_DRV_TURING_PB_OP_INCR, subchan, method, count);
}

uint32_t vbs_drv_turing_pb_hdr_nonincr(uint32_t subchan, uint32_t method,
                                       uint32_t count) {
    return pb_header(VBS_DRV_TURING_PB_OP_NONINCR, subchan, method, count);
}

static bool pb_args_ok(uint32_t subchan, uint32_t method, uint32_t count) {
     
     
    return subchan <= 7 && (method & 0x3u) == 0 && method <= 0x3ffcu &&
           count >= 1 && count <= 0x7ffu;
}

vbs_drv_status_t vbs_drv_turing_pb_emit_method1(vbs_drv_cmdbuf_t *cb,
                                                uint32_t subchan,
                                                uint32_t method,
                                                uint32_t value) {
    if (!cb || !pb_args_ok(subchan, method, 1))
        return VBS_DRV_ERR_INVALID_ARG;
    vbs_drv_status_t st = vbs_drv_cmdbuf_push(
        cb, vbs_drv_turing_pb_hdr_incr(subchan, method, 1));
    if (st != VBS_DRV_OK) return st;
    return vbs_drv_cmdbuf_push(cb, value);
}

vbs_drv_status_t vbs_drv_turing_pb_emit_methods(vbs_drv_cmdbuf_t *cb,
                                                uint32_t subchan,
                                                uint32_t first_method,
                                                const uint32_t *values,
                                                uint32_t count) {
    if (!cb || !values || !pb_args_ok(subchan, first_method, count))
        return VBS_DRV_ERR_INVALID_ARG;
     
    if (first_method + (count - 1) * 4u > 0x3ffcu)
        return VBS_DRV_ERR_INVALID_ARG;
    vbs_drv_status_t st = vbs_drv_cmdbuf_push(
        cb, vbs_drv_turing_pb_hdr_incr(subchan, first_method, count));
    if (st != VBS_DRV_OK) return st;
    return vbs_drv_cmdbuf_push_many(cb, values, count);
}

vbs_drv_status_t vbs_drv_turing_pb_emit_nop(vbs_drv_cmdbuf_t *cb,
                                            uint32_t subchan) {
     
    return vbs_drv_turing_pb_emit_method1(
        cb, subchan, VBS_DRV_TURING_MTHD_NO_OPERATION, 0);
}

vbs_drv_status_t vbs_drv_turing_pb_emit_wait_idle(vbs_drv_cmdbuf_t *cb,
                                                  uint32_t subchan) {
     
    return vbs_drv_turing_pb_emit_method1(
        cb, subchan, VBS_DRV_TURING_MTHD_WAIT_FOR_IDLE, 0);
}

vbs_drv_status_t vbs_drv_turing_pb_emit_invalidate_caches(vbs_drv_cmdbuf_t *cb,
                                                          uint32_t subchan) {
     
    return vbs_drv_turing_pb_emit_method1(
        cb, subchan, VBS_DRV_TURING_MTHD_INVALIDATE_SHADER_CACHES, 0);
}

vbs_drv_status_t vbs_drv_turing_pb_emit_inline_qmd(vbs_drv_cmdbuf_t *cb,
                                                   uint32_t subchan,
                                                   uint64_t qmd_va,
                                                   const vbs_drv_turing_qmd_t *qmd) {
    if (!cb || !qmd || qmd_va == 0) return VBS_DRV_ERR_INVALID_ARG;
     
     
     
    uint64_t shifted = qmd_va >> 8;
    vbs_drv_status_t st = vbs_drv_turing_pb_emit_method1(
        cb, subchan, VBS_DRV_TURING_MTHD_SET_INLINE_QMD_ADDR_A,
        (uint32_t)(shifted >> 32));
    if (st != VBS_DRV_OK) return st;
    st = vbs_drv_turing_pb_emit_method1(
        cb, subchan, VBS_DRV_TURING_MTHD_SET_INLINE_QMD_ADDR_B,
        (uint32_t)(shifted & 0xffffffffu));
    if (st != VBS_DRV_OK) return st;
     
     
     
    return vbs_drv_turing_pb_emit_methods(
        cb, subchan, VBS_DRV_TURING_MTHD_LOAD_INLINE_QMD_DATA_BASE,
        qmd->w, VBS_DRV_TURING_QMD_WORDS);
}

vbs_drv_status_t vbs_drv_turing_pb_emit_launch(vbs_drv_cmdbuf_t *cb,
                                               uint32_t subchan,
                                               uint64_t qmd_va) {
    if (!cb || qmd_va == 0 || qmd_va >= VBS_DRV_TURING_QMD_MAX_VA)
        return VBS_DRV_ERR_INVALID_ARG;
     
    vbs_drv_status_t st = vbs_drv_turing_pb_emit_method1(
        cb, subchan, VBS_DRV_TURING_MTHD_SEND_PCAS_A,
        (uint32_t)((qmd_va >> 8) & 0xffffffffu));
    if (st != VBS_DRV_OK) return st;
     
    st = vbs_drv_turing_pb_emit_method1(
        cb, subchan, VBS_DRV_TURING_MTHD_SEND_PCAS_B, 0);
    if (st != VBS_DRV_OK) return st;
     
     
    return vbs_drv_turing_pb_emit_method1(
        cb, subchan, VBS_DRV_TURING_MTHD_SEND_SIGNALING_PCAS_B,
        VBS_DRV_TURING_PCAS_LAUNCH);
}

vbs_drv_status_t vbs_drv_turing_pb_emit_set_qmd_version(vbs_drv_cmdbuf_t *cb,
                                                        uint32_t subchan,
                                                        uint32_t value) {
     
     
    return vbs_drv_turing_pb_emit_method1(
        cb, subchan, VBS_DRV_TURING_MTHD_SET_QMD_VERSION, value);
}

vbs_drv_status_t vbs_drv_turing_pb_emit_report_semaphore(vbs_drv_cmdbuf_t *cb,
                                                         uint32_t subchan,
                                                         uint64_t addr,
                                                         uint32_t payload,
                                                         uint32_t control) {
    if (!cb || addr == 0) return VBS_DRV_ERR_INVALID_ARG;
     
     
     
     
    uint32_t values[4];
    values[0] = (uint32_t)(addr & 0xffffffffu);
    values[1] = (uint32_t)(addr >> 32);
    values[2] = payload;
    values[3] = control;
    return vbs_drv_turing_pb_emit_methods(
        cb, subchan, VBS_DRV_TURING_MTHD_SET_REPORT_SEMAPHORE_A, values, 4);
}

vbs_drv_status_t vbs_drv_turing_pb_emit_launch_sequence(vbs_drv_cmdbuf_t *cb,
                                                        uint32_t subchan,
                                                        uint64_t qmd_va,
                                                        const vbs_drv_turing_qmd_t *qmd) {
    if (!cb || !qmd) return VBS_DRV_ERR_INVALID_ARG;
     
     
     
     
     
     
     
    vbs_drv_status_t st =
        vbs_drv_turing_pb_emit_inline_qmd(cb, subchan, qmd_va, qmd);
    if (st != VBS_DRV_OK) return st;
    st = vbs_drv_turing_pb_emit_invalidate_caches(cb, subchan);
    if (st != VBS_DRV_OK) return st;
    return vbs_drv_turing_pb_emit_launch(cb, subchan, qmd_va);
}
