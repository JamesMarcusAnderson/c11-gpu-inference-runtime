 




































#include "vbs_drv_alchemist.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

 
 
 

#if defined(__linux__)
#  if defined(__has_include)
#    if __has_include(<drm/xe_drm.h>) && __has_include(<drm/drm.h>)
#      define VBS_DRV_ALCHEMIST_HAVE_UAPI 1
#    endif
#  else
#    define VBS_DRV_ALCHEMIST_HAVE_UAPI 1
#  endif
#endif

#ifdef VBS_DRV_ALCHEMIST_HAVE_UAPI
 

#include <errno.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>

#include <drm/drm.h>
#include <drm/xe_drm.h>

 






#ifndef DRM_XE_MMAP_OFFSET_FLAG_PCI_BARRIER
#  define DRM_XE_MMAP_OFFSET_FLAG_PCI_BARRIER (1 << 0)
#endif

 

static char g_last_error[256];

const char *vbs_drv_alchemist_last_error(void) { return g_last_error; }

 
 
 

 


#define VBS_DRV_ALCHEMIST_FIRST_RENDER_NODE 128
#define VBS_DRV_ALCHEMIST_MAX_RENDER_NODES  16

 




#define VBS_DRV_ALCHEMIST_UMD_VA_BASE (1ULL << 32)

 






#define VBS_DRV_ALCHEMIST_BATCHBUF_BYTES (64u * 1024u)

 


#define VBS_DRV_ALCHEMIST_LAUNCH_TIMEOUT_MS 60000u

 
 
 
 

typedef struct {
    uint16_t pci_device_id;
    const char *die;  

} alchemist_pci_entry_t;

static const alchemist_pci_entry_t g_alchemist_pci_ids[] = {
     
    { 0x56A0, "DG2-G10" }, { 0x56A1, "DG2-G10" }, { 0x56A2, "DG2-G10" },
     
    { 0x56BE, "DG2-G10" }, { 0x56BF, "DG2-G10" },
     
    { 0x5690, "DG2-G10" }, { 0x5691, "DG2-G10" }, { 0x5692, "DG2-G10" },
     
    { 0x56C0, "DG2-G10" }, { 0x56C2, "DG2-G10" },
     
    { 0x56A5, "DG2-G11" }, { 0x56A6, "DG2-G11" },
    { 0x56B0, "DG2-G11" }, { 0x56B1, "DG2-G11" },
     
    { 0x56BA, "DG2-G11" }, { 0x56BB, "DG2-G11" },
    { 0x56BC, "DG2-G11" }, { 0x56BD, "DG2-G11" },
     
    { 0x5693, "DG2-G11" }, { 0x5694, "DG2-G11" }, { 0x5695, "DG2-G11" },
     
    { 0x56C1, "DG2-G11" },
     
    { 0x56A3, "DG2-G12" }, { 0x56A4, "DG2-G12" },
    { 0x56B2, "DG2-G12" }, { 0x56B3, "DG2-G12" },
     
    { 0x5696, "DG2-G12" }, { 0x5697, "DG2-G12" },
};

static const char *alchemist_pci_die(uint16_t id) {
    for (size_t i = 0;
         i < sizeof(g_alchemist_pci_ids) / sizeof(g_alchemist_pci_ids[0]); i++)
        if (g_alchemist_pci_ids[i].pci_device_id == id)
            return g_alchemist_pci_ids[i].die;
    return NULL;
}

 
static char g_node_paths[VBS_DRV_MAX_DEVICES][VBS_DRV_NODE_PATH_LEN];

 
 
 
 



 

static int alchemist_query(int fd, uint32_t query, void **out,
                       uint32_t *size_out) {
    struct drm_xe_device_query q;
    memset(&q, 0, sizeof(q));
    q.query = query;
    q.size = 0;
    q.data = 0;
    int r = vbs_drv_ioctl(fd, DRM_IOCTL_XE_DEVICE_QUERY, &q);
    if (r != 0) return r;
    if (q.size == 0) return -ENODATA;
    uint32_t size = q.size;
    void *buf = malloc(size);
    if (!buf) return -ENOMEM;
    memset(&q, 0, sizeof(q));
    q.query = query;
    q.size = size;
    q.data = (uint64_t)(uintptr_t)buf;
    r = vbs_drv_ioctl(fd, DRM_IOCTL_XE_DEVICE_QUERY, &q);
    if (r != 0) {
        free(buf);
        return r;
    }
    *out = buf;
    if (size_out) *size_out = size;
    return 0;
}

 
static uint32_t popcount_bytes(const uint8_t *p, size_t n) {
    uint32_t total = 0;
    for (size_t i = 0; i < n; i++) {
        uint8_t b = p[i];
        while (b) {
            total += b & 1u;
            b >>= 1;
        }
    }
    return total;
}

 





static uint32_t alchemist_eu_count(int fd) {
    void *reply = NULL;
    uint32_t size = 0;
    if (alchemist_query(fd, DRM_XE_DEVICE_QUERY_GT_TOPOLOGY, &reply, &size) != 0)
        return 0;
    uint32_t dss = 0, eu_per_dss = 0;
    size_t off = 0;
    while (off + sizeof(struct drm_xe_query_topology_mask) <= size) {
        const struct drm_xe_query_topology_mask *rec =
            (const struct drm_xe_query_topology_mask *)((const uint8_t *)reply +
                                                        off);
        uint32_t nbytes = rec->num_bytes;
        if (nbytes > size - off - sizeof(*rec))
            break;  
        if (rec->type == DRM_XE_TOPO_DSS_COMPUTE)
            dss = popcount_bytes(rec->mask, nbytes);
        else if (rec->type == DRM_XE_TOPO_EU_PER_DSS)
            eu_per_dss = popcount_bytes(rec->mask, nbytes);
        off += sizeof(*rec) + nbytes;
    }
    free(reply);
    if (off != size) return 0;  
    return dss * eu_per_dss;
}

 
 
 

 





static bool alchemist_check_node(int fd, vbs_drv_device_info_t *info,
                                 void *ctx) {
    (void)ctx;
    void *cfg_reply = NULL;
    if (alchemist_query(fd, DRM_XE_DEVICE_QUERY_CONFIG, &cfg_reply,
                    NULL) != 0)
        return false;
    struct drm_xe_query_config *cfg =
        (struct drm_xe_query_config *)cfg_reply;
    if (cfg->num_params <= DRM_XE_QUERY_CONFIG_REV_AND_DEVICE_ID) {
        free(cfg_reply);
        return false;
    }
    uint64_t rev_dev =
        cfg->info[DRM_XE_QUERY_CONFIG_REV_AND_DEVICE_ID];
    uint16_t pci_device = (uint16_t)(rev_dev & 0xffffu);
    uint32_t revision = (uint32_t)((rev_dev >> 16) & 0xffu);
    const char *die = alchemist_pci_die(pci_device);
    free(cfg_reply);
    if (!die)
        return false;  
    snprintf(info->name, sizeof(info->name),
             "Intel Arc Alchemist (%s, Xe-HPG)", die);
    info->pci_vendor_id = VBS_DRV_ALCHEMIST_PCI_VENDOR;
    info->pci_device_id = pci_device;
    info->chipset_id = revision;
     

    void *mem_reply = NULL;
    if (alchemist_query(fd, DRM_XE_DEVICE_QUERY_MEM_REGIONS, &mem_reply,
                    NULL) == 0) {
        struct drm_xe_query_mem_regions *mr =
            (struct drm_xe_query_mem_regions *)mem_reply;
        uint64_t vram = 0, sysmem = 0;
        for (uint32_t i = 0; i < mr->num_mem_regions; i++) {
            if (mr->mem_regions[i].mem_class ==
                DRM_XE_MEM_REGION_CLASS_VRAM)
                vram += mr->mem_regions[i].total_size;
            else if (mr->mem_regions[i].mem_class ==
                     DRM_XE_MEM_REGION_CLASS_SYSMEM)
                sysmem += mr->mem_regions[i].total_size;
        }
        info->memory_bytes = vram != 0 ? vram : sysmem;
        free(mem_reply);
    }
    info->compute_units = alchemist_eu_count(fd);
     
    info->max_push_count = 1;
    return true;
}

static vbs_drv_status_t alchemist_probe(vbs_drv_device_info_t *infos,
                                    size_t cap, size_t *count) {
    return vbs_drv_scan_render_nodes(VBS_DRV_ALCHEMIST_FIRST_RENDER_NODE,
        VBS_DRV_ALCHEMIST_MAX_RENDER_NODES, "xe", alchemist_check_node,
        NULL, infos, cap, count, g_node_paths);
}

 
 
 

typedef struct {
    uint32_t handle;      
    uint64_t map_offset;  
    uint64_t va;          
    size_t   va_size;     
    bool     mapped;      
    bool     in_vram;     
} alchemist_bo_t;

typedef struct {
    int fd;               
    uint32_t vm_id;       
    uint32_t exec_queue_id;  
    struct drm_xe_engine_class_instance compute_engine;
    uint32_t vram_instance;    
    uint32_t sysmem_instance;
    uint32_t vram_min_page;    
    uint32_t sysmem_min_page;
    bool     has_vram;
    uint32_t va_bits;
    alchemist_bo_t batchbuf;  
    alchemist_bo_t statebo;   
    void *batchbuf_ptr;   
    void *statebo_ptr;    
    vbs_drv_fence_t last_fence;  
} alchemist_dev_t;

static size_t round_up_to(size_t size, size_t align) {
    return (size + align - 1) & ~(align - 1);
}

 






static int alchemist_vm_bind(alchemist_dev_t *id, uint32_t vm_id, uint32_t handle,
                         uint64_t va, uint64_t size, bool unbind) {
    struct drm_xe_vm_bind_op op;
    memset(&op, 0, sizeof(op));
    op.obj = handle;
    op.pat_index = 0;
    op.obj_offset = 0;
    op.range = size;
    op.addr = va;
    op.op = unbind ? DRM_XE_VM_BIND_OP_UNMAP : DRM_XE_VM_BIND_OP_MAP;
    op.flags = 0;
    struct drm_xe_vm_bind vb;
    memset(&vb, 0, sizeof(vb));
    vb.vm_id = vm_id;
    vb.exec_queue_id = 0;  
    vb.num_binds = 1;
    vb.bind = op;
    vb.num_syncs = 0;
    vb.syncs = 0;
    return vbs_drv_ioctl(id->fd, DRM_IOCTL_XE_VM_BIND, &vb);
}

 





static vbs_drv_status_t alchemist_bo_create(vbs_drv_device_t *dev,
                                        alchemist_bo_t *bo, size_t size,
                                        uint32_t region_instance,
                                        uint32_t min_page, bool is_vram,
                                        bool host_visible,
                                        void **cpu_ptr_out) {
    alchemist_dev_t *id = (alchemist_dev_t *)dev->vendor;
     
    if (region_instance >= 32) return VBS_DRV_ERR_INVALID_ARG;
    memset(bo, 0, sizeof(*bo));
    size_t align = min_page > 4096 ? min_page : 4096;
    size_t alloc_size = round_up_to(size, align);
    if (alloc_size < size) return VBS_DRV_ERR_INVALID_ARG;  
     

    struct drm_xe_gem_create gc;
    memset(&gc, 0, sizeof(gc));
    gc.size = alloc_size;
    gc.placement = 1u << region_instance;
    gc.flags = 0;
    if (is_vram && host_visible)
        gc.flags |= DRM_XE_GEM_CREATE_FLAG_NEEDS_VISIBLE_VRAM;
    int r = vbs_drv_ioctl(id->fd, DRM_IOCTL_XE_GEM_CREATE, &gc);
    if (r != 0) {
        vbs_drv_note_error(g_last_error, sizeof(g_last_error), "DRM_IOCTL_XE_GEM_CREATE", -r);
        return VBS_DRV_ERR_IO;
    }
    bo->handle = gc.handle;
    bo->in_vram = is_vram;
     
    vbs_drv_status_t st =
        vbs_drv_va_alloc(&dev->va_space, alloc_size, align, &bo->va);
    if (st != VBS_DRV_OK) {
        vbs_drv_note_error(g_last_error, sizeof(g_last_error), "GPU VA allocation", 0);
        goto fail_close;
    }
    bo->va_size = alloc_size;
    r = alchemist_vm_bind(id, id->vm_id, bo->handle, bo->va, alloc_size, false);
    if (r != 0) {
        vbs_drv_note_error(g_last_error, sizeof(g_last_error), "DRM_IOCTL_XE_VM_BIND (MAP)", -r);
        vbs_drv_va_free(&dev->va_space, bo->va, bo->va_size);
        bo->va = 0;
        goto fail_close;
    }
    if (host_visible && cpu_ptr_out) {
        *cpu_ptr_out = NULL;
         

        struct drm_xe_gem_mmap_offset mo;
        memset(&mo, 0, sizeof(mo));
        mo.handle = bo->handle;
        mo.flags = is_vram ? DRM_XE_MMAP_OFFSET_FLAG_PCI_BARRIER : 0;
        r = vbs_drv_ioctl(id->fd, DRM_IOCTL_XE_GEM_MMAP_OFFSET, &mo);
        if (r != 0) {
            vbs_drv_note_error(g_last_error, sizeof(g_last_error), "DRM_IOCTL_XE_GEM_MMAP_OFFSET", -r);
            goto fail_unbind;
        }
        bo->map_offset = mo.offset;
        void *ptr = mmap(NULL, alloc_size, PROT_READ | PROT_WRITE,
                         MAP_SHARED, id->fd, (off_t)bo->map_offset);
        if (ptr == MAP_FAILED) {
            vbs_drv_note_error(g_last_error, sizeof(g_last_error), "mmap GEM buffer", errno);
            goto fail_unbind;
        }
        bo->mapped = true;
        *cpu_ptr_out = ptr;
    }
    return VBS_DRV_OK;

fail_unbind:
    alchemist_vm_bind(id, id->vm_id, bo->handle, bo->va, bo->va_size, true);
    vbs_drv_va_free(&dev->va_space, bo->va, bo->va_size);
    bo->va = 0;
fail_close:
    vbs_drv_gem_close(id->fd, bo->handle);
    bo->handle = 0;
    return VBS_DRV_ERR_IO;
}

 


static void alchemist_bo_destroy(vbs_drv_device_t *dev, alchemist_bo_t *bo) {
    alchemist_dev_t *id = (alchemist_dev_t *)dev->vendor;
    if (!id || id->fd < 0) return;
    bo->mapped = false;
    if (bo->va != 0 && id->vm_id != 0) {
        alchemist_vm_bind(id, id->vm_id, bo->handle, bo->va, bo->va_size, true);
        vbs_drv_va_free(&dev->va_space, bo->va, bo->va_size);
        bo->va = 0;
    }
    if (bo->handle != 0) {
        vbs_drv_gem_close(id->fd, bo->handle);
        bo->handle = 0;
    }
}

 
 
 
 





 

 




static void alchemist_teardown(vbs_drv_device_t *dev, bool drop_fence) {
    alchemist_dev_t *id = (alchemist_dev_t *)dev->vendor;
    if (drop_fence && id->last_fence != VBS_DRV_FENCE_NONE &&
        id->fd >= 0) {
        vbs_drv_syncobj_destroy(id->fd, (uint32_t)id->last_fence);
        id->last_fence = VBS_DRV_FENCE_NONE;
    }
    if (id->batchbuf_ptr) {
        munmap(id->batchbuf_ptr, id->batchbuf.va_size);
        id->batchbuf_ptr = NULL;
    }
    if (id->statebo_ptr) {
        munmap(id->statebo_ptr, id->statebo.va_size);
        id->statebo_ptr = NULL;
    }
    alchemist_bo_destroy(dev, &id->batchbuf);
    alchemist_bo_destroy(dev, &id->statebo);
    if (id->exec_queue_id != 0 && id->fd >= 0) {
        struct drm_xe_exec_queue_destroy eqd;
        memset(&eqd, 0, sizeof(eqd));
        eqd.exec_queue_id = id->exec_queue_id;
        vbs_drv_ioctl(id->fd, DRM_IOCTL_XE_EXEC_QUEUE_DESTROY, &eqd);
        id->exec_queue_id = 0;
    }
    if (id->vm_id != 0 && id->fd >= 0) {
        struct drm_xe_vm_destroy vd;
        memset(&vd, 0, sizeof(vd));
        vd.vm_id = id->vm_id;
        vbs_drv_ioctl(id->fd, DRM_IOCTL_XE_VM_DESTROY, &vd);
        id->vm_id = 0;
    }
    if (id->fd >= 0) {
        close(id->fd);
        id->fd = -1;
    }
    free(id);
    dev->vendor = NULL;
}

static vbs_drv_status_t alchemist_open(size_t index, vbs_drv_device_t *dev) {
    if (index >= VBS_DRV_MAX_DEVICES || !dev) return VBS_DRV_ERR_INVALID_ARG;
    alchemist_dev_t *id = (alchemist_dev_t *)calloc(1, sizeof(alchemist_dev_t));
    if (!id) return VBS_DRV_ERR_NO_MEMORY;
    id->fd = -1;
    id->last_fence = VBS_DRV_FENCE_NONE;
    dev->vendor = id;

     
    id->fd = open(g_node_paths[index], O_RDWR);
    if (id->fd < 0) {
        vbs_drv_note_error(g_last_error, sizeof(g_last_error), "open render node", errno);
        free(id);
        dev->vendor = NULL;
        return VBS_DRV_ERR_IO;
    }

     

    void *eng_reply = NULL;
    int r = alchemist_query(id->fd, DRM_XE_DEVICE_QUERY_ENGINES, &eng_reply, NULL);
    if (r != 0) {
        vbs_drv_note_error(g_last_error, sizeof(g_last_error), "DRM_IOCTL_XE_DEVICE_QUERY (ENGINES)", -r);
        goto fail;
    }
    struct drm_xe_query_engines *engines =
        (struct drm_xe_query_engines *)eng_reply;
    bool found_compute = false;
    for (uint32_t i = 0; i < engines->num_engines; i++) {
        if (engines->engines[i].instance.engine_class ==
            DRM_XE_ENGINE_CLASS_COMPUTE) {
            id->compute_engine = engines->engines[i].instance;
            found_compute = true;
            break;
        }
    }
    free(eng_reply);
    if (!found_compute) {
        vbs_drv_note_error(g_last_error, sizeof(g_last_error), "no COMPUTE engine instance found", 0);
        goto fail;
    }

     

    void *mem_reply = NULL;
    r = alchemist_query(id->fd, DRM_XE_DEVICE_QUERY_MEM_REGIONS, &mem_reply, NULL);
    if (r != 0) {
        vbs_drv_note_error(g_last_error, sizeof(g_last_error), "DRM_IOCTL_XE_DEVICE_QUERY (MEM_REGIONS)", -r);
        goto fail;
    }
    struct drm_xe_query_mem_regions *mr =
        (struct drm_xe_query_mem_regions *)mem_reply;
    bool found_sysmem = false;
    id->has_vram = false;
    for (uint32_t i = 0; i < mr->num_mem_regions; i++) {
        if (mr->mem_regions[i].mem_class == DRM_XE_MEM_REGION_CLASS_VRAM) {
            id->vram_instance = mr->mem_regions[i].instance;
            id->vram_min_page = mr->mem_regions[i].min_page_size;
            id->has_vram = true;
        } else if (mr->mem_regions[i].mem_class ==
                   DRM_XE_MEM_REGION_CLASS_SYSMEM) {
            id->sysmem_instance = mr->mem_regions[i].instance;
            id->sysmem_min_page = mr->mem_regions[i].min_page_size;
            found_sysmem = true;
        }
    }
    free(mem_reply);
    if (!found_sysmem) {
        vbs_drv_note_error(g_last_error, sizeof(g_last_error), "no sysmem memory region found", 0);
        goto fail;
    }

     
    void *cfg_reply = NULL;
    r = alchemist_query(id->fd, DRM_XE_DEVICE_QUERY_CONFIG, &cfg_reply, NULL);
    if (r != 0) {
        vbs_drv_note_error(g_last_error, sizeof(g_last_error), "DRM_IOCTL_XE_DEVICE_QUERY (CONFIG)", -r);
        goto fail;
    }
    struct drm_xe_query_config *cfg = (struct drm_xe_query_config *)cfg_reply;
    uint32_t va_bits = 0;
    if (cfg->num_params > DRM_XE_QUERY_CONFIG_VA_BITS)
        va_bits = (uint32_t)cfg->info[DRM_XE_QUERY_CONFIG_VA_BITS];
    free(cfg_reply);
     

    if (va_bits <= 32 || va_bits >= 64) {
        vbs_drv_note_error(g_last_error, sizeof(g_last_error), "CONFIG query returned an unusable VA_BITS", 0);
        goto fail;
    }
    id->va_bits = va_bits;

     

    struct drm_xe_vm_create vc;
    memset(&vc, 0, sizeof(vc));
    vc.flags = 0;
    r = vbs_drv_ioctl(id->fd, DRM_IOCTL_XE_VM_CREATE, &vc);
    if (r != 0) {
        vbs_drv_note_error(g_last_error, sizeof(g_last_error), "DRM_IOCTL_XE_VM_CREATE", -r);
        goto fail;
    }
    id->vm_id = vc.vm_id;
    dev->va_base = VBS_DRV_ALCHEMIST_UMD_VA_BASE;
    dev->va_size = (1ULL << va_bits) - VBS_DRV_ALCHEMIST_UMD_VA_BASE;
    if (vbs_drv_va_init(&dev->va_space, dev->va_base, dev->va_size) !=
        VBS_DRV_OK) {
        vbs_drv_note_error(g_last_error, sizeof(g_last_error), "GPU VA space init", 0);
        goto fail;
    }

     


    struct drm_xe_exec_queue_create eqc;
    memset(&eqc, 0, sizeof(eqc));
    eqc.width = 1;
    eqc.num_placements = 1;
    eqc.vm_id = id->vm_id;
    eqc.flags = 0;
    eqc.instances = (uint64_t)(uintptr_t)&id->compute_engine;
    r = vbs_drv_ioctl(id->fd, DRM_IOCTL_XE_EXEC_QUEUE_CREATE, &eqc);
    if (r != 0) {
        vbs_drv_note_error(g_last_error, sizeof(g_last_error), "DRM_IOCTL_XE_EXEC_QUEUE_CREATE", -r);
        goto fail;
    }
    id->exec_queue_id = eqc.exec_queue_id;

     


    vbs_drv_status_t st = alchemist_bo_create(
        dev, &id->batchbuf, VBS_DRV_ALCHEMIST_BATCHBUF_BYTES,
        id->sysmem_instance, id->sysmem_min_page, false, true,
        &id->batchbuf_ptr);
    if (st != VBS_DRV_OK) goto fail;
    st = alchemist_bo_create(dev, &id->statebo, VBS_DRV_ALCHEMIST_STATE_BYTES,
                         id->sysmem_instance, id->sysmem_min_page, false,
                         true, &id->statebo_ptr);
    if (st != VBS_DRV_OK) goto fail;
    return VBS_DRV_OK;

fail:
     
    alchemist_teardown(dev, false);
    return VBS_DRV_ERR_IO;
}

static void alchemist_close(vbs_drv_device_t *dev) {
    if (!dev || !dev->vendor) return;
    alchemist_teardown(dev, true);
}

 
 
 

static vbs_drv_status_t alchemist_alloc_buffer(vbs_drv_device_t *dev,
                                           size_t size, uint32_t flags,
                                           vbs_drv_buffer_t *buf) {
    if (!dev || !dev->vendor || !buf || size == 0)
        return VBS_DRV_ERR_INVALID_ARG;
    alchemist_dev_t *id = (alchemist_dev_t *)dev->vendor;
    alchemist_bo_t *bo = (alchemist_bo_t *)calloc(1, sizeof(alchemist_bo_t));
    if (!bo) return VBS_DRV_ERR_NO_MEMORY;
    buf->vendor = bo;
    buf->size = size;
    buf->flags = flags;
    bool host_visible = (flags & VBS_DRV_BUF_HOST_VISIBLE) != 0;
    bool device_local = (flags & VBS_DRV_BUF_DEVICE_LOCAL) != 0;
    void *cpu_ptr = NULL;
    vbs_drv_status_t st;
     




    if (device_local && id->has_vram) {
        st = alchemist_bo_create(dev, bo, size, id->vram_instance,
                             id->vram_min_page, true, host_visible,
                             host_visible ? &cpu_ptr : NULL);
        if (st == VBS_DRV_OK) {
            buf->alloc_size = bo->va_size;
            buf->gpu_va = bo->va;
            buf->host_ptr = cpu_ptr;
            return VBS_DRV_OK;
        }
         
    }
    st = alchemist_bo_create(dev, bo, size, id->sysmem_instance,
                         id->sysmem_min_page, false, host_visible,
                         host_visible ? &cpu_ptr : NULL);
    if (st != VBS_DRV_OK)
        return vbs_drv_drop_failed_buffer(buf, bo, st);
    buf->alloc_size = bo->va_size;
    buf->gpu_va = bo->va;
    buf->host_ptr = cpu_ptr;  
    return VBS_DRV_OK;
}

static void alchemist_free_buffer(vbs_drv_buffer_t *buf) {
    if (!buf || !buf->vendor) return;
    alchemist_bo_t *bo = (alchemist_bo_t *)buf->vendor;
    vbs_drv_device_t *dev = buf->device;
    if (buf->host_ptr) {
        munmap(buf->host_ptr, bo->va_size);
        buf->host_ptr = NULL;
    }
    alchemist_bo_destroy(dev, bo);
    free(bo);
    buf->vendor = NULL;
}

static vbs_drv_status_t alchemist_map_buffer(vbs_drv_buffer_t *buf) {
    if (!buf) return VBS_DRV_ERR_INVALID_ARG;
     

    return buf->host_ptr ? VBS_DRV_OK : VBS_DRV_ERR_NOT_SUPPORTED;
}

static void alchemist_unmap_buffer(vbs_drv_buffer_t *buf) {
    (void)buf;  
}

static vbs_drv_status_t alchemist_cpu_begin(vbs_drv_buffer_t *buf,
                                        bool for_write) {
    (void)for_write;
    if (!buf || !buf->vendor || !buf->device || !buf->device->vendor)
        return VBS_DRV_ERR_INVALID_ARG;
     



    return VBS_DRV_OK;
}

static void alchemist_cpu_end(vbs_drv_buffer_t *buf) {
    (void)buf;  
}

 
 
 

 


static vbs_drv_status_t alchemist_wait_idle(alchemist_dev_t *id) {
    if (id->last_fence == VBS_DRV_FENCE_NONE) return VBS_DRV_OK;
    vbs_drv_status_t st =
        vbs_drv_syncobj_wait(id->fd, (uint32_t)id->last_fence, 0,
                             g_last_error, sizeof(g_last_error));
    vbs_drv_syncobj_destroy(id->fd, (uint32_t)id->last_fence);
    id->last_fence = VBS_DRV_FENCE_NONE;
    return st;
}

static vbs_drv_status_t alchemist_submit(vbs_drv_device_t *dev,
                                     const vbs_drv_cmdbuf_t *cb,
                                     vbs_drv_fence_t *fence_out) {
    if (!dev || !dev->vendor || !cb || !cb->words || cb->count == 0 ||
        !fence_out)
        return VBS_DRV_ERR_INVALID_ARG;
    alchemist_dev_t *id = (alchemist_dev_t *)dev->vendor;
    if (id->fd < 0 || id->exec_queue_id == 0 || !id->batchbuf_ptr)
        return VBS_DRV_ERR_NOT_READY;
     

    if ((cb->count & 1u) != 0) return VBS_DRV_ERR_INVALID_ARG;
    size_t bytes = cb->count * sizeof(uint32_t);
    if (bytes > VBS_DRV_ALCHEMIST_BATCHBUF_BYTES)
        return VBS_DRV_ERR_INVALID_ARG;
    *fence_out = VBS_DRV_FENCE_NONE;
     

    vbs_drv_status_t st = alchemist_wait_idle(id);
    if (st != VBS_DRV_OK) return st;
     
    memcpy(id->batchbuf_ptr, cb->words, bytes);
     


    uint32_t sync_handle = 0;
    st = vbs_drv_syncobj_create(id->fd, &sync_handle, g_last_error, sizeof(g_last_error));
    if (st != VBS_DRV_OK) return st;
    struct drm_xe_sync sync;
    memset(&sync, 0, sizeof(sync));
    sync.type = DRM_XE_SYNC_TYPE_SYNCOBJ;
    sync.flags = DRM_XE_SYNC_FLAG_SIGNAL;
    sync.handle = sync_handle;
    sync.timeline_value = 0;
    struct drm_xe_exec exec;
    memset(&exec, 0, sizeof(exec));
    exec.exec_queue_id = id->exec_queue_id;
    exec.num_syncs = 1;
    exec.syncs = (uint64_t)(uintptr_t)&sync;
    exec.address = id->batchbuf.va;
    exec.num_batch_buffer = 1;
    int r = vbs_drv_ioctl(id->fd, DRM_IOCTL_XE_EXEC, &exec);
    if (r != 0) {
        vbs_drv_note_error(g_last_error, sizeof(g_last_error), "DRM_IOCTL_XE_EXEC", -r);
        vbs_drv_syncobj_destroy(id->fd, sync_handle);
        return VBS_DRV_ERR_IO;
    }
    *fence_out = (vbs_drv_fence_t)sync_handle;
    id->last_fence = *fence_out;
    return VBS_DRV_OK;
}

static vbs_drv_status_t alchemist_fence_wait(vbs_drv_device_t *dev,
                                         vbs_drv_fence_t fence,
                                         uint32_t timeout_ms) {
    if (!dev || !dev->vendor) return VBS_DRV_ERR_INVALID_ARG;
    if (fence == VBS_DRV_FENCE_NONE) return VBS_DRV_OK;
    alchemist_dev_t *id = (alchemist_dev_t *)dev->vendor;
    if (id->fd < 0) return VBS_DRV_ERR_NOT_READY;
    return vbs_drv_syncobj_wait(id->fd, (uint32_t)fence, timeout_ms, g_last_error, sizeof(g_last_error));
}

static void alchemist_fence_free(vbs_drv_device_t *dev, vbs_drv_fence_t fence) {
    if (!dev || !dev->vendor || fence == VBS_DRV_FENCE_NONE) return;
    alchemist_dev_t *id = (alchemist_dev_t *)dev->vendor;
    if (id->fd < 0) return;
    if (id->last_fence == fence) id->last_fence = VBS_DRV_FENCE_NONE;
    vbs_drv_syncobj_destroy(id->fd, (uint32_t)fence);
}

 
 
 

static vbs_drv_status_t alchemist_launch(vbs_drv_device_t *dev,
                                     const vbs_drv_launch_desc_t *desc) {
    if (!dev || !dev->vendor || !desc) return VBS_DRV_ERR_INVALID_ARG;
    alchemist_dev_t *id = (alchemist_dev_t *)dev->vendor;
    if (id->fd < 0 || id->exec_queue_id == 0 || !id->statebo_ptr)
        return VBS_DRV_ERR_NOT_READY;
     
    vbs_drv_status_t ost = vbs_drv_launch_buffers_on_device(dev, desc);
    if (ost != VBS_DRV_OK) return ost;
     

    if ((desc->code_offset & 0x3fu) != 0) {
        vbs_drv_note_error(g_last_error, sizeof(g_last_error), "launch: code_offset is not 64-byte aligned", 0);
        return VBS_DRV_ERR_INVALID_ARG;
    }
    if (desc->shared_mem_bytes > VBS_DRV_ALCHEMIST_MAX_SLM_BYTES) {
        vbs_drv_note_error(g_last_error, sizeof(g_last_error), "launch: shared memory exceeds the 64 KiB SLM cap", 0);
        return VBS_DRV_ERR_INVALID_ARG;
    }
    if (desc->barrier_count > 7) {
        vbs_drv_note_error(g_last_error, sizeof(g_last_error), "launch: barrier count exceeds 7", 0);
        return VBS_DRV_ERR_INVALID_ARG;
    }
     


    if (desc->code->alloc_size > UINT32_MAX) {
        vbs_drv_note_error(g_last_error, sizeof(g_last_error), "launch: code buffer too large", 0);
        return VBS_DRV_ERR_INVALID_ARG;
    }
    for (uint32_t i = 0; i < desc->const_buf_count; i++)
        if (desc->const_bufs[i]->size > UINT32_MAX) {
            vbs_drv_note_error(g_last_error, sizeof(g_last_error), "launch: constant buffer too large", 0);
            return VBS_DRV_ERR_INVALID_ARG;
        }
    uint64_t sem_va = 0;
    if (desc->use_semaphore) {
        sem_va = desc->sem_buf->gpu_va + desc->sem_offset;
        if ((sem_va & 0x7u) != 0) {
            vbs_drv_note_error(g_last_error, sizeof(g_last_error), "launch: semaphore address is not 8-byte aligned", 0);
            return VBS_DRV_ERR_INVALID_ARG;
        }
    }
     

    vbs_drv_status_t st = alchemist_wait_idle(id);
    if (st != VBS_DRV_OK) return st;

     


    uint32_t *bt = (uint32_t *)((uint8_t *)id->statebo_ptr +
                                VBS_DRV_ALCHEMIST_STATE_BINDING_TABLE_OFF);
    uint8_t *ss_base = (uint8_t *)id->statebo_ptr +
                       VBS_DRV_ALCHEMIST_STATE_SURFACE_OFF;
    for (uint32_t i = 0; i < desc->const_buf_count; i++) {
        vbs_drv_alchemist_surface_state_t ss;
        st = vbs_drv_alchemist_surface_build(desc->const_bufs[i]->gpu_va,
                                         (uint32_t)desc->const_bufs[i]->size,
                                         &ss);
        if (st != VBS_DRV_OK) return st;
        memcpy(ss_base + i * VBS_DRV_ALCHEMIST_SURFACE_STATE_BYTES, &ss,
               sizeof(ss));
        bt[i] = vbs_drv_alchemist_binding_entry(
            i * VBS_DRV_ALCHEMIST_SURFACE_STATE_BYTES);
    }

    vbs_drv_alchemist_launch_params_t lp;
    memset(&lp, 0, sizeof(lp));
    lp.code_va = desc->code->gpu_va;
    lp.code_offset = (uint32_t)desc->code_offset;
    lp.code_size = (uint32_t)desc->code->alloc_size;
    lp.state_va = id->statebo.va;
    lp.const_count = desc->const_buf_count;
    lp.grid_x = desc->grid_x;
    lp.grid_y = desc->grid_y;
    lp.grid_z = desc->grid_z;
    lp.block_x = desc->block_x;
    lp.block_y = desc->block_y;
    lp.block_z = desc->block_z;
    lp.slm_bytes = desc->shared_mem_bytes;
    lp.barrier_count = desc->barrier_count;
    lp.use_semaphore = desc->use_semaphore;
    lp.sem_va = sem_va;
    lp.sem_payload = desc->sem_payload;

    vbs_drv_cmdbuf_t cb;
    st = vbs_drv_cmdbuf_init(&cb, 128);
    if (st != VBS_DRV_OK) return st;
    st = vbs_drv_alchemist_emit_launch_sequence(&cb, &lp);
    if (st != VBS_DRV_OK) {
        vbs_drv_cmdbuf_free(&cb);
        return st;
    }
     

    vbs_drv_fence_t fence = VBS_DRV_FENCE_NONE;
    st = alchemist_submit(dev, &cb, &fence);
    vbs_drv_cmdbuf_free(&cb);
    if (st != VBS_DRV_OK) return st;
    st = alchemist_fence_wait(dev, fence, VBS_DRV_ALCHEMIST_LAUNCH_TIMEOUT_MS);
    alchemist_fence_free(dev, fence);
    return st;
}

static vbs_drv_status_t alchemist_synchronize(vbs_drv_device_t *dev) {
    if (!dev || !dev->vendor) return VBS_DRV_ERR_INVALID_ARG;
    alchemist_dev_t *id = (alchemist_dev_t *)dev->vendor;
    if (id->last_fence == VBS_DRV_FENCE_NONE) return VBS_DRV_OK;
    return alchemist_wait_idle(id);
}

static const vbs_drv_ops_t g_alchemist_ops = {
    .name = "alchemist",
    .probe = alchemist_probe,
    .open = alchemist_open,
    .close = alchemist_close,
    .alloc_buffer = alchemist_alloc_buffer,
    .free_buffer = alchemist_free_buffer,
    .map_buffer = alchemist_map_buffer,
    .unmap_buffer = alchemist_unmap_buffer,
    .cpu_begin = alchemist_cpu_begin,
    .cpu_end = alchemist_cpu_end,
    .submit = alchemist_submit,
    .fence_wait = alchemist_fence_wait,
    .fence_free = alchemist_fence_free,
    .launch = alchemist_launch,
    .synchronize = alchemist_synchronize,
};

vbs_drv_status_t vbs_drv_alchemist_register(void) {
    return vbs_drv_register_ops(&g_alchemist_ops);
}

#else  
 

static char g_fallback_err[] = "native Alchemist driver needs Linux + Xe DRM";

const char *vbs_drv_alchemist_last_error(void) { return g_fallback_err; }

vbs_drv_status_t vbs_drv_alchemist_register(void) {
    return vbs_drv_register_ops(vbs_drv_unavailable_ops("alchemist"));
}

#endif  
