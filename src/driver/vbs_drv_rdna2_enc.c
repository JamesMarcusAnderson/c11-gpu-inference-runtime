 

















#include "vbs_drv_rdna2.h"

 
 
 

uint32_t vbs_drv_rdna2_cp_addr(uint32_t mm) {
     

    return mm + VBS_DRV_RDNA2_SEG0_BASE;
}

uint32_t vbs_drv_rdna2_sh_reg_offset(uint32_t cp_addr) {
     



    return cp_addr - VBS_DRV_RDNA2_SH_REG_BASE;
}

 
 
 

uint32_t vbs_drv_rdna2_vgprs_field(uint32_t vgprs_used, bool wave32) {
     


    uint32_t group = wave32 ? 8u : 4u;
    uint32_t encoded = (vgprs_used + group - 1u) / group;
    if (encoded == 0) return 0;
    return encoded - 1u;
}

uint32_t vbs_drv_rdna2_pgm_rsrc1(uint32_t vgprs_used, bool wave32) {
    uint32_t v = vbs_drv_rdna2_vgprs_field(vgprs_used, wave32);
    return (v & VBS_DRV_RDNA2_RSRC1_VGPRS_MASK)
           << VBS_DRV_RDNA2_RSRC1_VGPRS_SHIFT;
     

}

uint32_t vbs_drv_rdna2_pgm_rsrc2(uint32_t user_sgpr_count,
                               uint32_t lds_bytes, bool scratch_en,
                               bool *ok) {
    if (ok) *ok = false;
     

    if (user_sgpr_count > VBS_DRV_RDNA2_USER_DATA_COUNT) return 0;
     
    if (lds_bytes > VBS_DRV_RDNA2_MAX_LDS_BYTES) return 0;
     

    uint32_t lds_size = (lds_bytes + 511u) / 512u;
    if (lds_size > VBS_DRV_RDNA2_RSRC2_LDS_SIZE_MASK) return 0;
    uint32_t v = 0;
    if (scratch_en) v |= VBS_DRV_RDNA2_RSRC2_SCRATCH_EN;
    v |= (user_sgpr_count & VBS_DRV_RDNA2_RSRC2_USER_SGPR_MASK)
         << VBS_DRV_RDNA2_RSRC2_USER_SGPR_SHIFT;
    v |= lds_size << VBS_DRV_RDNA2_RSRC2_LDS_SIZE_SHIFT;
    if (ok) *ok = true;
    return v;
}

 
 
 

uint32_t vbs_drv_rdna2_pm4_hdr(uint32_t opcode, uint32_t body_dwords,
                             bool shader_type) {
     


    uint32_t count = body_dwords == 0 ? 0 : body_dwords - 1u;
    return (3u << 30) | ((count & 0x3FFFu) << 16) |
           ((opcode & 0xFFu) << 8) | (shader_type ? (1u << 1) : 0u);
}

vbs_drv_status_t vbs_drv_rdna2_pm4_set_sh_reg(vbs_drv_cmdbuf_t *cb,
                                            uint32_t sh_offset,
                                            const uint32_t *values,
                                            uint32_t count) {
    if (!cb || (count > 0 && !values) || count == 0 ||
        count > 0x3FFEu)
        return VBS_DRV_ERR_INVALID_ARG;
     

    if (sh_offset > 0xFFFFu) return VBS_DRV_ERR_INVALID_ARG;
     

    vbs_drv_status_t st = vbs_drv_cmdbuf_push(
        cb, vbs_drv_rdna2_pm4_hdr(VBS_DRV_RDNA2_PM4_SET_SH_REG, count + 1u,
                                true));
    if (st != VBS_DRV_OK) return st;
    st = vbs_drv_cmdbuf_push(cb, sh_offset);
    if (st != VBS_DRV_OK) return st;
    return vbs_drv_cmdbuf_push_many(cb, values, count);
}

vbs_drv_status_t vbs_drv_rdna2_pm4_dispatch_direct(vbs_drv_cmdbuf_t *cb,
                                                 uint32_t dim_x,
                                                 uint32_t dim_y,
                                                 uint32_t dim_z,
                                                 uint32_t initiator) {
    if (!cb) return VBS_DRV_ERR_INVALID_ARG;
     

    vbs_drv_status_t st = vbs_drv_cmdbuf_push(
        cb, vbs_drv_rdna2_pm4_hdr(VBS_DRV_RDNA2_PM4_DISPATCH_DIRECT, 4u,
                                true));
    if (st != VBS_DRV_OK) return st;
    uint32_t body[4] = { dim_x, dim_y, dim_z, initiator };
    return vbs_drv_cmdbuf_push_many(cb, body, 4);
}

vbs_drv_status_t vbs_drv_rdna2_pm4_nop(vbs_drv_cmdbuf_t *cb) {
    if (!cb) return VBS_DRV_ERR_INVALID_ARG;
     

    return vbs_drv_cmdbuf_push(cb, VBS_DRV_RDNA2_PM4_TYPE2_FILLER);
}

 
 
 

static uint32_t sh_off(uint32_t mm) {
    return vbs_drv_rdna2_sh_reg_offset(vbs_drv_rdna2_cp_addr(mm));
}

vbs_drv_status_t vbs_drv_rdna2_build_launch_ib(
    const vbs_drv_launch_desc_t *desc, vbs_drv_cmdbuf_t *cb) {
    if (!cb) return VBS_DRV_ERR_INVALID_ARG;
    vbs_drv_status_t vst = vbs_drv_validate_launch_desc(desc);
    if (vst != VBS_DRV_OK) return vst;
    if (desc->use_semaphore)
        return VBS_DRV_ERR_NOT_SUPPORTED;  
     

    if (desc->block_x > VBS_DRV_RDNA2_NUM_THREAD_FULL_MASK ||
        desc->block_y > VBS_DRV_RDNA2_NUM_THREAD_FULL_MASK ||
        desc->block_z > VBS_DRV_RDNA2_NUM_THREAD_FULL_MASK)
        return VBS_DRV_ERR_INVALID_ARG;
     

    uint64_t code_va = desc->code->gpu_va + desc->code_offset;
    if ((code_va & (VBS_DRV_RDNA2_CODE_ENTRY_ALIGN - 1u)) != 0)
        return VBS_DRV_ERR_INVALID_ARG;
     

    if (desc->const_buf_count * 2u > VBS_DRV_RDNA2_USER_DATA_COUNT)
        return VBS_DRV_ERR_INVALID_ARG;

     

    uint32_t rsrc1 =
        vbs_drv_rdna2_pgm_rsrc1(desc->register_count, false);
     

    bool rsrc2_ok = false;
    uint32_t rsrc2 = vbs_drv_rdna2_pgm_rsrc2(
        desc->const_buf_count * 2u, desc->shared_mem_bytes, false,
        &rsrc2_ok);
    if (!rsrc2_ok) return VBS_DRV_ERR_INVALID_ARG;
     
    uint32_t rsrc3 = 0;

    vbs_drv_status_t st;
     

    uint32_t pgm[2] = { (uint32_t)(code_va & 0xFFFFFFFFu),
                        (uint32_t)(code_va >> 32) };
    st = vbs_drv_rdna2_pm4_set_sh_reg(
        cb, sh_off(VBS_DRV_RDNA2_MM_PGM_LO), pgm, 2);
    if (st != VBS_DRV_OK) return st;
    uint32_t rsrc12[2] = { rsrc1, rsrc2 };
    st = vbs_drv_rdna2_pm4_set_sh_reg(
        cb, sh_off(VBS_DRV_RDNA2_MM_PGM_RSRC1), rsrc12, 2);
    if (st != VBS_DRV_OK) return st;
    st = vbs_drv_rdna2_pm4_set_sh_reg(
        cb, sh_off(VBS_DRV_RDNA2_MM_PGM_RSRC3), &rsrc3, 1);
    if (st != VBS_DRV_OK) return st;
    uint32_t threads[3] = { desc->block_x, desc->block_y,
                            desc->block_z };
    st = vbs_drv_rdna2_pm4_set_sh_reg(
        cb, sh_off(VBS_DRV_RDNA2_MM_NUM_THREAD_X), threads, 3);
    if (st != VBS_DRV_OK) return st;
     


    if (desc->const_buf_count > 0) {
        uint32_t ud[VBS_DRV_RDNA2_USER_DATA_COUNT];
        for (uint32_t i = 0; i < desc->const_buf_count; i++) {
            uint64_t va = desc->const_bufs[i]->gpu_va;
            ud[2 * i] = (uint32_t)(va & 0xFFFFFFFFu);
            ud[2 * i + 1] = (uint32_t)(va >> 32);
        }
        st = vbs_drv_rdna2_pm4_set_sh_reg(
            cb, sh_off(VBS_DRV_RDNA2_MM_USER_DATA_0), ud,
            desc->const_buf_count * 2u);
        if (st != VBS_DRV_OK) return st;
    }
     


    return vbs_drv_rdna2_pm4_dispatch_direct(
        cb, desc->grid_x, desc->grid_y, desc->grid_z,
        VBS_DRV_RDNA2_INITIATOR_COMPUTE_EN);
}
