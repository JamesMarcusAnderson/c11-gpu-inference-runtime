 













#include "vbs_drv_alchemist.h"

#include <string.h>

 
 
 

static bool is_pow2_u32(uint32_t v) {
    return v != 0 && (v & (v - 1)) == 0;
}

 


static bool slm_enum_for_bytes(uint32_t bytes, uint32_t *out) {
    static const uint32_t sizes_kb[8] = { 0, 1, 2, 4, 8, 16, 32, 64 };
    for (uint32_t i = 0; i < 8; i++) {
        if (bytes <= sizes_kb[i] * 1024u) {
            *out = i;
            return true;
        }
    }
    return false;
}

 
 
 

vbs_drv_status_t vbs_drv_alchemist_emit_noop(vbs_drv_cmdbuf_t *cb) {
    if (!cb) return VBS_DRV_ERR_INVALID_ARG;
    return vbs_drv_cmdbuf_push(cb, VBS_DRV_ALCHEMIST_MI_NOOP);
}

vbs_drv_status_t vbs_drv_alchemist_emit_batch_end(vbs_drv_cmdbuf_t *cb) {
    if (!cb) return VBS_DRV_ERR_INVALID_ARG;
    return vbs_drv_cmdbuf_push(cb, VBS_DRV_ALCHEMIST_MI_BATCH_BUFFER_END);
}

vbs_drv_status_t vbs_drv_alchemist_emit_pipeline_select_gpgpu(
    vbs_drv_cmdbuf_t *cb) {
    if (!cb) return VBS_DRV_ERR_INVALID_ARG;
    return vbs_drv_cmdbuf_push(cb, VBS_DRV_ALCHEMIST_PIPELINE_SELECT_GPGPU);
}

 
 
 

vbs_drv_status_t vbs_drv_alchemist_emit_state_base_address(
    vbs_drv_cmdbuf_t *cb,
    uint64_t general_base, uint32_t general_size,
    uint64_t surface_base,
    uint64_t instr_base, uint32_t instr_size) {
    if (!cb) return VBS_DRV_ERR_INVALID_ARG;
     


    if ((general_base & 0xfffu) != 0 || (surface_base & 0xfffu) != 0 ||
        (instr_base & 0xfffu) != 0 ||
        general_base >= (1ULL << VBS_DRV_ALCHEMIST_VA_BITS) ||
        surface_base >= (1ULL << VBS_DRV_ALCHEMIST_VA_BITS) ||
        instr_base >= (1ULL << VBS_DRV_ALCHEMIST_VA_BITS) ||
        general_size == 0 || (general_size & 0xfffu) != 0 ||
        instr_size == 0 || (instr_size & 0xfffu) != 0)
        return VBS_DRV_ERR_INVALID_ARG;

    uint32_t w[VBS_DRV_ALCHEMIST_STATE_BASE_ADDRESS_WORDS];
    memset(w, 0, sizeof(w));
    w[0] = VBS_DRV_ALCHEMIST_STATE_BASE_ADDRESS_DW0;
     

    w[1] = (uint32_t)(general_base & 0xfffff000u) | 1u;
    w[2] = (uint32_t)(general_base >> 32);
     

     
    w[4] = (uint32_t)(surface_base & 0xfffff000u) | 1u;
    w[5] = (uint32_t)(surface_base >> 32);
     
     
     
    w[10] = (uint32_t)(instr_base & 0xfffff000u) | 1u;
    w[11] = (uint32_t)(instr_base >> 32);
     
    w[12] = (general_size & 0xfffff000u) | 1u;
     
     
     
    w[15] = (instr_size & 0xfffff000u) | 1u;
     
    return vbs_drv_cmdbuf_push_many(cb, w, sizeof(w) / sizeof(w[0]));
}

 
 
 

vbs_drv_status_t vbs_drv_alchemist_emit_binding_table_pool(
    vbs_drv_cmdbuf_t *cb, uint64_t pool_base, uint32_t pool_size) {
    if (!cb) return VBS_DRV_ERR_INVALID_ARG;
    if ((pool_base & 0xfffu) != 0 ||
        pool_base >= (1ULL << VBS_DRV_ALCHEMIST_VA_BITS) ||
        pool_size == 0 || (pool_size & 0xfffu) != 0)
        return VBS_DRV_ERR_INVALID_ARG;
    uint32_t w[VBS_DRV_ALCHEMIST_BINDING_TABLE_POOL_ALLOC_WORDS];
    w[0] = VBS_DRV_ALCHEMIST_BINDING_TABLE_POOL_ALLOC_DW0;
     

    w[1] = (uint32_t)(pool_base & 0xfffff000u);
    w[2] = (uint32_t)(pool_base >> 32);
     
    w[3] = pool_size & 0xfffff000u;
    return vbs_drv_cmdbuf_push_many(cb, w, sizeof(w) / sizeof(w[0]));
}

 
 
 

static vbs_drv_status_t emit_pipe_control(vbs_drv_cmdbuf_t *cb,
                                          uint32_t dw0_extra,
                                          uint32_t dw1_extra) {
    uint32_t w[VBS_DRV_ALCHEMIST_PIPE_CONTROL_WORDS];
    memset(w, 0, sizeof(w));
    w[0] = VBS_DRV_ALCHEMIST_PIPE_CONTROL_DW0 | dw0_extra;
    w[1] = dw1_extra;
     

    return vbs_drv_cmdbuf_push_many(cb, w, sizeof(w) / sizeof(w[0]));
}

vbs_drv_status_t vbs_drv_alchemist_emit_pipe_control_ic_invalidate(
    vbs_drv_cmdbuf_t *cb) {
    if (!cb) return VBS_DRV_ERR_INVALID_ARG;
     

    return emit_pipe_control(cb, 0,
                             VBS_DRV_ALCHEMIST_PC_CS_STALL |
                                 VBS_DRV_ALCHEMIST_PC_IC_INVALIDATE);
}

vbs_drv_status_t vbs_drv_alchemist_emit_pipe_control_flush(
    vbs_drv_cmdbuf_t *cb) {
    if (!cb) return VBS_DRV_ERR_INVALID_ARG;
     

    return emit_pipe_control(cb,
                             VBS_DRV_ALCHEMIST_PC_HDC_FLUSH |
                                 VBS_DRV_ALCHEMIST_PC_UNTYPED_L1_FLUSH,
                             VBS_DRV_ALCHEMIST_PC_CS_STALL);
}

 
 
 

vbs_drv_status_t vbs_drv_alchemist_iface_build(
    const vbs_drv_alchemist_iface_params_t *p,
    vbs_drv_alchemist_iface_desc_t *out) {
    if (!p || !out) return VBS_DRV_ERR_INVALID_ARG;
     

    if ((p->kernel_start_offset & 0x3fu) != 0)
        return VBS_DRV_ERR_INVALID_ARG;
     
    if ((p->binding_table_offset & 0x1fu) != 0 ||
        p->binding_table_offset > 0x1fffffe0u)
        return VBS_DRV_ERR_INVALID_ARG;
    if (p->barrier_count > 7)
        return VBS_DRV_ERR_INVALID_ARG;
    if (p->thread_count < 1 ||
        p->thread_count > VBS_DRV_ALCHEMIST_MAX_THREADS)
        return VBS_DRV_ERR_INVALID_ARG;
    uint32_t slm_enum = 0;
    if (!slm_enum_for_bytes(p->slm_bytes, &slm_enum))
        return VBS_DRV_ERR_INVALID_ARG;

    memset(out, 0, sizeof(*out));
     

    out->w[0] = p->kernel_start_offset & 0xffffffc0u;
    out->w[1] = 0;
     

    out->w[2] = 0;
     
    out->w[3] = 0;
     

    out->w[4] = p->binding_table_offset & 0x1fffffe0u;
     


    out->w[5] = (p->barrier_count << 28) | (slm_enum << 16) |
                (p->thread_count & 0x3ffu);
     
    out->w[6] = 0;
    out->w[7] = 0;
    return VBS_DRV_OK;
}

 
 
 

vbs_drv_status_t vbs_drv_alchemist_surface_build(
    uint64_t base_va, uint32_t size_bytes,
    vbs_drv_alchemist_surface_state_t *out) {
    if (!out) return VBS_DRV_ERR_INVALID_ARG;
    if (size_bytes == 0 || (size_bytes & 0x3u) != 0 ||
        (base_va & 0x3u) != 0)
        return VBS_DRV_ERR_INVALID_ARG;
    memset(out, 0, sizeof(*out));
     


    out->w[0] = (4u << 29);
     
    out->w[1] = 0;
     



    uint32_t elements = size_bytes / 4u;
    uint32_t width = elements - 1;
    if (width > 0x3fffu) width = 0x3fffu;
    out->w[2] = width;
     
     
    out->w[8] = (uint32_t)(base_va & 0xffffffffu);
    out->w[9] = (uint32_t)(base_va >> 32);
     
    return VBS_DRV_OK;
}

uint32_t vbs_drv_alchemist_binding_entry(uint32_t surface_state_offset) {
     


    return surface_state_offset & 0xffffffc0u;
}

 
 
 

vbs_drv_status_t vbs_drv_alchemist_emit_walker(
    vbs_drv_cmdbuf_t *cb, const vbs_drv_alchemist_walker_params_t *p) {
    if (!cb || !p) return VBS_DRV_ERR_INVALID_ARG;
    if (p->grid_x == 0 || p->grid_y == 0 || p->grid_z == 0)
        return VBS_DRV_ERR_INVALID_ARG;
    if (p->block_x == 0 || p->block_y == 0 || p->block_z == 0 ||
        p->block_x > VBS_DRV_ALCHEMIST_MAX_LWS ||
        p->block_y > VBS_DRV_ALCHEMIST_MAX_LWS ||
        p->block_z > VBS_DRV_ALCHEMIST_MAX_LWS)
        return VBS_DRV_ERR_INVALID_ARG;
    uint32_t lws = p->block_x * p->block_y * p->block_z;
    if (lws == 0 || lws > VBS_DRV_ALCHEMIST_MAX_LWS)
        return VBS_DRV_ERR_INVALID_ARG;
     

    uint32_t threads = p->iface.w[5] & 0x3ffu;
    if (threads < 1 || threads > VBS_DRV_ALCHEMIST_MAX_THREADS)
        return VBS_DRV_ERR_INVALID_ARG;
    if (!((uint32_t)VBS_DRV_ALCHEMIST_SIMD * (threads - 1) < lws &&
          lws <= (uint32_t)VBS_DRV_ALCHEMIST_SIMD * threads))
        return VBS_DRV_ERR_INVALID_ARG;
    if (p->use_semaphore && (p->sem_va & 0x7u) != 0)
        return VBS_DRV_ERR_INVALID_ARG;

     






    bool x_pow2 = is_pow2_u32(p->block_x);
    bool y_pow2 = is_pow2_u32(p->block_y);
    bool z_pow2 = is_pow2_u32(p->block_z);
    unsigned non_pow2 = (x_pow2 ? 0u : 1u) + (y_pow2 ? 0u : 1u) +
                        (z_pow2 ? 0u : 1u);
    if (non_pow2 > 1) return VBS_DRV_ERR_INVALID_ARG;
     




    uint32_t walk_order = 0;  
    if (!x_pow2) walk_order = 5;       
    else if (!y_pow2) walk_order = 1;  
     

     




    if (p->block_y > 1 && p->block_x == 1)
        return VBS_DRV_ERR_INVALID_ARG;
    if (p->block_z > 1 && (p->block_x == 1 || p->block_y == 1))
        return VBS_DRV_ERR_INVALID_ARG;
     



    uint32_t emit_local = 0;
    if (p->block_x > 1) emit_local |= (1u << 0);  
    if (p->block_y > 1) emit_local |= (1u << 1);  
    if (p->block_z > 1) emit_local |= (1u << 2);  
     



     

    uint32_t remainder = lws - (uint32_t)VBS_DRV_ALCHEMIST_SIMD * (threads - 1);
    uint32_t exec_mask;
    if (remainder >= (uint32_t)VBS_DRV_ALCHEMIST_SIMD) exec_mask = 0xffffu;
    else exec_mask = (1u << remainder) - 1u;

    uint32_t w[VBS_DRV_ALCHEMIST_COMPUTE_WALKER_WORDS];
    memset(w, 0, sizeof(w));
    w[0] = VBS_DRV_ALCHEMIST_COMPUTE_WALKER_DW0;
     
     

     
     





    w[4] = (1u << 30) | (1u << 29) | (emit_local << 26) |
           (walk_order << 22) | (1u << 17);
    w[5] = exec_mask;
     
    w[6] = ((p->block_z - 1) << 20) | ((p->block_y - 1) << 10) |
           (p->block_x - 1);
     
    w[7] = p->grid_x;
    w[8] = p->grid_y;
    w[9] = p->grid_z;
     


     
    memcpy(&w[18], p->iface.w, sizeof(p->iface.w));
     

    if (p->use_semaphore) {
         




        w[26] = (1u << 12) | (1u << 2) | 1u;
         
        w[27] = (uint32_t)(p->sem_va & 0xffffffffu);
        w[28] = (uint32_t)(p->sem_va >> 32);
         

        w[29] = p->sem_payload;
        w[30] = 0;
    }
     
    return vbs_drv_cmdbuf_push_many(cb, w, sizeof(w) / sizeof(w[0]));
}

 
 
 

vbs_drv_status_t vbs_drv_alchemist_emit_launch_sequence(
    vbs_drv_cmdbuf_t *cb, const vbs_drv_alchemist_launch_params_t *p) {
    if (!cb || !p) return VBS_DRV_ERR_INVALID_ARG;
    if (p->code_va == 0 || p->state_va == 0)
        return VBS_DRV_ERR_INVALID_ARG;
    if ((p->code_offset & 0x3fu) != 0)
        return VBS_DRV_ERR_INVALID_ARG;
    if (p->code_size == 0 || (p->code_size & 0xfffu) != 0)
        return VBS_DRV_ERR_INVALID_ARG;
    if (p->const_count > VBS_DRV_MAX_CONST_BUFFERS)
        return VBS_DRV_ERR_INVALID_ARG;
    if (p->grid_x == 0 || p->grid_y == 0 || p->grid_z == 0 ||
        p->block_x == 0 || p->block_y == 0 || p->block_z == 0)
        return VBS_DRV_ERR_INVALID_ARG;
    uint32_t lws = p->block_x * p->block_y * p->block_z;
    if (lws == 0 || lws > VBS_DRV_ALCHEMIST_MAX_LWS)
        return VBS_DRV_ERR_INVALID_ARG;

     

    uint32_t threads =
        (lws + (uint32_t)VBS_DRV_ALCHEMIST_SIMD - 1u) /
        (uint32_t)VBS_DRV_ALCHEMIST_SIMD;
    if (threads > VBS_DRV_ALCHEMIST_MAX_THREADS)
        return VBS_DRV_ERR_INVALID_ARG;

    vbs_drv_alchemist_iface_params_t ip;
    memset(&ip, 0, sizeof(ip));
    ip.kernel_start_offset = p->code_offset;
    ip.binding_table_offset = VBS_DRV_ALCHEMIST_STATE_BINDING_TABLE_OFF;
    ip.slm_bytes = p->slm_bytes;
    ip.barrier_count = p->barrier_count;
    ip.thread_count = threads;
    vbs_drv_alchemist_iface_desc_t iface;
    vbs_drv_status_t st = vbs_drv_alchemist_iface_build(&ip, &iface);
    if (st != VBS_DRV_OK) return st;

     


    st = vbs_drv_alchemist_emit_state_base_address(
        cb, p->code_va, p->code_size,
        p->state_va + VBS_DRV_ALCHEMIST_STATE_SURFACE_OFF,
        p->code_va, p->code_size);
    if (st != VBS_DRV_OK) return st;

     

    if (p->const_count > 0) {
        st = vbs_drv_alchemist_emit_binding_table_pool(
            cb, p->state_va + VBS_DRV_ALCHEMIST_STATE_BINDING_TABLE_OFF,
            VBS_DRV_ALCHEMIST_STATE_SURFACE_OFF);
        if (st != VBS_DRV_OK) return st;
    }

    st = vbs_drv_alchemist_emit_pipe_control_ic_invalidate(cb);
    if (st != VBS_DRV_OK) return st;

    vbs_drv_alchemist_walker_params_t wp;
    memset(&wp, 0, sizeof(wp));
    wp.grid_x = p->grid_x;
    wp.grid_y = p->grid_y;
    wp.grid_z = p->grid_z;
    wp.block_x = p->block_x;
    wp.block_y = p->block_y;
    wp.block_z = p->block_z;
    wp.iface = iface;
    wp.use_semaphore = p->use_semaphore;
    wp.sem_va = p->sem_va;
    wp.sem_payload = p->sem_payload;
    st = vbs_drv_alchemist_emit_walker(cb, &wp);
    if (st != VBS_DRV_OK) return st;

    st = vbs_drv_alchemist_emit_pipe_control_flush(cb);
    if (st != VBS_DRV_OK) return st;

    return vbs_drv_alchemist_emit_batch_end(cb);
}
