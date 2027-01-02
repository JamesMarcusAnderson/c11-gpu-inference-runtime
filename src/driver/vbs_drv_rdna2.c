 

































#include "vbs_drv_rdna2.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

 
 
 

#if defined(__linux__)
#  if defined(__has_include)
#    if __has_include(<drm/amdgpu_drm.h>) && __has_include(<drm/drm.h>)
#      define VBS_DRV_RDNA2_HAVE_UAPI 1
#    endif
#  else
#    define VBS_DRV_RDNA2_HAVE_UAPI 1
#  endif
#endif

#ifdef VBS_DRV_RDNA2_HAVE_UAPI
 

#include <errno.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <time.h>
#include <unistd.h>

#include <drm/drm.h>
#include <drm/amdgpu_drm.h>

 

static char g_last_error[256];

const char *vbs_drv_rdna2_last_error(void) { return g_last_error; }

 
 
 

 

#define VBS_DRV_RDNA2_FIRST_RENDER_NODE 128
#define VBS_DRV_RDNA2_MAX_RENDER_NODES  16

 


#define VBS_DRV_RDNA2_IB_BYTES (64u * 1024u)

 


#define VBS_DRV_RDNA2_LAUNCH_TIMEOUT_MS 60000u

 
#define VBS_DRV_RDNA2_PAGE_SIZE 4096u

 

#define VBS_DRV_RDNA2_MAX_SUBMIT_BOS 16u

 
static char g_node_paths[VBS_DRV_MAX_DEVICES][VBS_DRV_NODE_PATH_LEN];

 
 
 

 

typedef struct {
    uint32_t handle;     
    uint64_t va;         
    size_t   alloc_size; 
    void    *host_ptr;   
} rdna2_buf_t;

typedef struct {
    int fd;                  
    uint32_t ctx_id;         
    uint32_t ring;           
    uint32_t ib_start_align; 
    uint32_t ib_size_align;  
    uint32_t cu_count;       
    uint32_t wavefront_size; 
    uint32_t fw_me, fw_pfp, fw_ce, fw_mec;  
    rdna2_buf_t ib;            
    vbs_drv_fence_t last_fence;  
} rdna2_dev_t;

 
 
 

 

static int rdna2_info(int fd, uint32_t query, void *out, uint32_t out_size,
                    uint32_t sel0, uint32_t sel1) {
    struct drm_amdgpu_info info;
    memset(&info, 0, sizeof(info));
    info.return_pointer = (uint64_t)(uintptr_t)out;
    info.return_size = out_size;
    info.query = query;
     

    info.query_hw_ip.type = sel0;
    info.query_hw_ip.ip_instance = sel1;
    return vbs_drv_ioctl(fd, DRM_IOCTL_AMDGPU_INFO, &info);
}

static int rdna2_info_dev(int fd, struct drm_amdgpu_info_device *dev) {
    return rdna2_info(fd, AMDGPU_INFO_DEV_INFO, dev, (uint32_t)sizeof(*dev),
                    0, 0);
}

 







static bool rdna2_gc_version_ok(int fd) {
    struct drm_amdgpu_info_hw_ip hwip;
    memset(&hwip, 0, sizeof(hwip));
    if (rdna2_info(fd, AMDGPU_INFO_HW_IP_INFO, &hwip,
                 (uint32_t)sizeof(hwip), AMDGPU_HW_IP_GFX, 0) != 0)
        return false;
    if (hwip.hw_ip_version_major != 0 || hwip.hw_ip_version_minor != 0)
        return hwip.hw_ip_version_major == VBS_DRV_RDNA2_GC_MAJOR &&
               hwip.hw_ip_version_minor == VBS_DRV_RDNA2_GC_MINOR;
    uint32_t disc = hwip.ip_discovery_version;
    return ((disc >> 16) & 0xFFu) == VBS_DRV_RDNA2_GC_MAJOR &&
           ((disc >> 8) & 0xFFu) == VBS_DRV_RDNA2_GC_MINOR;
}

 


static int rdna2_fw_version(int fd, uint32_t fw_type, uint32_t *ver_out) {
    struct drm_amdgpu_info_firmware fw;
    memset(&fw, 0, sizeof(fw));
     

    int r = rdna2_info(fd, AMDGPU_INFO_FW_VERSION, &fw,
                     (uint32_t)sizeof(fw), fw_type, 0);
    if (r == 0) *ver_out = fw.ver;
    return r;
}

 
 
 

 




static bool rdna2_check_node(int fd, vbs_drv_device_info_t *info,
                             void *ctx) {
    (void)ctx;
    struct drm_amdgpu_info_device dinfo;
    memset(&dinfo, 0, sizeof(dinfo));
    if (rdna2_info_dev(fd, &dinfo) != 0 ||
        dinfo.family != VBS_DRV_RDNA2_FAMILY_NV)
        return false;
    if (!rdna2_gc_version_ok(fd))
        return false;  
    snprintf(info->name, sizeof(info->name),
             "AMD Navi 21 (RDNA 2, gfx1030, device 0x%04x)",
             dinfo.device_id);
     

    info->pci_device_id = (uint16_t)dinfo.device_id;
    info->chipset_id = dinfo.chip_rev;
    info->compute_units = dinfo.cu_active_number;
     

    struct drm_amdgpu_memory_info mem;
    memset(&mem, 0, sizeof(mem));
    if (rdna2_info(fd, AMDGPU_INFO_MEMORY, &mem,
                 (uint32_t)sizeof(mem), 0, 0) == 0)
        info->memory_bytes = mem.vram.total_heap_size;
    return true;
}

static vbs_drv_status_t rdna2_probe(vbs_drv_device_info_t *infos,
                                  size_t cap, size_t *count) {
    return vbs_drv_scan_render_nodes(VBS_DRV_RDNA2_FIRST_RENDER_NODE,
        VBS_DRV_RDNA2_MAX_RENDER_NODES, "amdgpu", rdna2_check_node,
        NULL, infos, cap, count, g_node_paths);
}

 
 
 

static size_t rdna2_round_page(size_t size) {
    return (size + VBS_DRV_RDNA2_PAGE_SIZE - 1u) &
           ~(size_t)(VBS_DRV_RDNA2_PAGE_SIZE - 1u);
}

 





static vbs_drv_status_t rdna2_create_buffer(rdna2_dev_t *ad,
                                          vbs_drv_device_t *dev,
                                          size_t size, uint64_t domains,
                                          uint64_t domain_flags,
                                          uint64_t va_align,
                                          bool host_visible,
                                          rdna2_buf_t *out) {
    memset(out, 0, sizeof(*out));
    size_t alloc_size = rdna2_round_page(size);
    if (alloc_size == 0) return VBS_DRV_ERR_INVALID_ARG;

    union drm_amdgpu_gem_create create;
    memset(&create, 0, sizeof(create));
    create.in.bo_size = alloc_size;
    create.in.alignment = VBS_DRV_RDNA2_PAGE_SIZE;
    create.in.domains = domains;
    create.in.domain_flags = domain_flags;
    int r = vbs_drv_ioctl(ad->fd, DRM_IOCTL_AMDGPU_GEM_CREATE, &create);
    if (r != 0) {
        vbs_drv_note_error(g_last_error, sizeof(g_last_error), "DRM_IOCTL_AMDGPU_GEM_CREATE", -r);
        return VBS_DRV_ERR_IO;
    }
    out->handle = create.out.handle;
    out->alloc_size = alloc_size;

     

    uint64_t va = 0;
    vbs_drv_status_t st = vbs_drv_va_alloc(
        &dev->va_space, alloc_size, va_align, &va);
    if (st != VBS_DRV_OK) {
        vbs_drv_gem_close(ad->fd, out->handle);
        out->handle = 0;
        return st;
    }
    struct drm_amdgpu_gem_va gem_va;
    memset(&gem_va, 0, sizeof(gem_va));
    gem_va.handle = out->handle;
    gem_va.operation = AMDGPU_VA_OP_MAP;
    gem_va.flags = AMDGPU_VM_PAGE_READABLE | AMDGPU_VM_PAGE_WRITEABLE |
                   AMDGPU_VM_PAGE_EXECUTABLE;
    gem_va.va_address = va;
    gem_va.offset_in_bo = 0;
    gem_va.map_size = alloc_size;
    r = vbs_drv_ioctl(ad->fd, DRM_IOCTL_AMDGPU_GEM_VA, &gem_va);
    if (r != 0) {
        vbs_drv_note_error(g_last_error, sizeof(g_last_error), "DRM_IOCTL_AMDGPU_GEM_VA (MAP)", -r);
        vbs_drv_va_free(&dev->va_space, va, alloc_size);
        goto fail_gem;
    }
    out->va = va;

    if (host_visible) {
        union drm_amdgpu_gem_mmap mmap_arg;
        memset(&mmap_arg, 0, sizeof(mmap_arg));
        mmap_arg.in.handle = out->handle;
        r = vbs_drv_ioctl(ad->fd, DRM_IOCTL_AMDGPU_GEM_MMAP, &mmap_arg);
        if (r != 0) {
            vbs_drv_note_error(g_last_error, sizeof(g_last_error), "DRM_IOCTL_AMDGPU_GEM_MMAP", -r);
            goto fail_va;
        }
        void *ptr = mmap(NULL, alloc_size, PROT_READ | PROT_WRITE,
                         MAP_SHARED, ad->fd,
                         (off_t)mmap_arg.out.addr_ptr);
        if (ptr == MAP_FAILED) {
            vbs_drv_note_error(g_last_error, sizeof(g_last_error), "mmap (GEM buffer)", errno);
            goto fail_va;
        }
        out->host_ptr = ptr;
    }
    return VBS_DRV_OK;

fail_va:
    memset(&gem_va, 0, sizeof(gem_va));
    gem_va.handle = out->handle;
    gem_va.operation = AMDGPU_VA_OP_UNMAP;
    gem_va.va_address = out->va;
    gem_va.map_size = alloc_size;
    vbs_drv_ioctl(ad->fd, DRM_IOCTL_AMDGPU_GEM_VA, &gem_va);
    vbs_drv_va_free(&dev->va_space, out->va, alloc_size);
    out->va = 0;
fail_gem:
    vbs_drv_gem_close(ad->fd, out->handle);
    out->handle = 0;
    return VBS_DRV_ERR_IO;
}

static void rdna2_destroy_buffer(rdna2_dev_t *ad, vbs_drv_device_t *dev,
                               rdna2_buf_t *buf) {
    if (!buf || buf->handle == 0) return;
    if (buf->host_ptr) {
        munmap(buf->host_ptr, buf->alloc_size);
        buf->host_ptr = NULL;
    }
    if (buf->va != 0) {
        struct drm_amdgpu_gem_va gem_va;
        memset(&gem_va, 0, sizeof(gem_va));
        gem_va.handle = buf->handle;
        gem_va.operation = AMDGPU_VA_OP_UNMAP;
        gem_va.va_address = buf->va;
        gem_va.map_size = buf->alloc_size;
        vbs_drv_ioctl(ad->fd, DRM_IOCTL_AMDGPU_GEM_VA, &gem_va);
        if (dev) vbs_drv_va_free(&dev->va_space, buf->va,
                                 buf->alloc_size);
        buf->va = 0;
    }
    vbs_drv_gem_close(ad->fd, buf->handle);
    buf->handle = 0;
}

 
 
 

static vbs_drv_status_t rdna2_open(size_t index, vbs_drv_device_t *dev) {
    if (!dev || index >= VBS_DRV_MAX_DEVICES)
        return VBS_DRV_ERR_INVALID_ARG;
    rdna2_dev_t *ad = (rdna2_dev_t *)calloc(1, sizeof(rdna2_dev_t));
    if (!ad) return VBS_DRV_ERR_NO_MEMORY;
    ad->fd = -1;
    ad->last_fence = VBS_DRV_FENCE_NONE;
    dev->vendor = ad;

     









    int fd = open(g_node_paths[index], O_RDWR);
    if (fd < 0) {
        vbs_drv_note_error(g_last_error, sizeof(g_last_error), "open (render node)", errno);
        goto fail;
    }
    ad->fd = fd;

     

    struct drm_amdgpu_info_device dinfo;
    memset(&dinfo, 0, sizeof(dinfo));
    if (rdna2_info_dev(fd, &dinfo) != 0) {
        vbs_drv_note_error_msg(g_last_error, sizeof(g_last_error), "AMDGPU_INFO_DEV_INFO query failed");
        goto fail;
    }
    if (dinfo.family != VBS_DRV_RDNA2_FAMILY_NV) {
        vbs_drv_note_error_msg(g_last_error, sizeof(g_last_error), "device is not an AMD Navi GPU (family != 143)");
        goto fail;
    }
    if (!rdna2_gc_version_ok(fd)) {
        vbs_drv_note_error_msg(g_last_error, sizeof(g_last_error), "device is not GC 10.3.0 (Navi 21); "
                      "this driver's register table is GC 10.3.0 only");
        goto fail;
    }
    ad->cu_count = dinfo.cu_active_number;
    ad->wavefront_size = dinfo.wave_front_size;
    dev->info.compute_units = dinfo.cu_active_number;
    dev->info.chipset_id = dinfo.chip_rev;
    dev->info.pci_device_id = (uint16_t)dinfo.device_id;

     


    struct drm_amdgpu_info_hw_ip hwip;
    memset(&hwip, 0, sizeof(hwip));
    if (rdna2_info(fd, AMDGPU_INFO_HW_IP_INFO, &hwip,
                 (uint32_t)sizeof(hwip), AMDGPU_HW_IP_COMPUTE,
                 0) != 0) {
        vbs_drv_note_error_msg(g_last_error, sizeof(g_last_error), "AMDGPU_INFO_HW_IP_INFO (COMPUTE) query failed");
        goto fail;
    }
    if (hwip.available_rings == 0) {
        vbs_drv_note_error_msg(g_last_error, sizeof(g_last_error), "no compute rings available");
        goto fail;
    }
    ad->ring = 0;
    while (((hwip.available_rings >> ad->ring) & 1u) == 0) ad->ring++;
    ad->ib_start_align = hwip.ib_start_alignment != 0
        ? hwip.ib_start_alignment : VBS_DRV_RDNA2_PAGE_SIZE;
    ad->ib_size_align = hwip.ib_size_alignment != 0
        ? hwip.ib_size_alignment : sizeof(uint32_t);

     




    const struct {
        uint32_t type;
        const char *name;
        uint32_t *slot;
    } fw_checks[] = {
        { AMDGPU_INFO_FW_GFX_ME, "me", &ad->fw_me },
        { AMDGPU_INFO_FW_GFX_PFP, "pfp", &ad->fw_pfp },
        { AMDGPU_INFO_FW_GFX_CE, "ce", &ad->fw_ce },
        { AMDGPU_INFO_FW_GFX_MEC, "mec", &ad->fw_mec },
    };
    for (size_t i = 0; i < sizeof(fw_checks) / sizeof(fw_checks[0]); i++) {
        uint32_t ver = 0;
        if (rdna2_fw_version(fd, fw_checks[i].type, &ver) != 0 ||
            ver == 0) {
            char msg[256];
            snprintf(msg, sizeof(msg),
                     "kernel did not load the %s firmware "
                     "(sienna_cichlid_%s.bin) — install linux-firmware",
                     fw_checks[i].name, fw_checks[i].name);
            vbs_drv_note_error_msg(g_last_error, sizeof(g_last_error), msg);
            goto fail;
        }
        *fw_checks[i].slot = ver;
    }

     
    union drm_amdgpu_ctx ctx;
    memset(&ctx, 0, sizeof(ctx));
    ctx.in.op = AMDGPU_CTX_OP_ALLOC_CTX;
    ctx.in.priority = AMDGPU_CTX_PRIORITY_NORMAL;
    if (vbs_drv_ioctl(fd, DRM_IOCTL_AMDGPU_CTX, &ctx) != 0) {
        vbs_drv_note_error(g_last_error, sizeof(g_last_error), "DRM_IOCTL_AMDGPU_CTX (ALLOC)", errno);
        goto fail;
    }
    ad->ctx_id = ctx.out.alloc.ctx_id;

     

    if (dinfo.virtual_address_max <= dinfo.virtual_address_offset) {
        vbs_drv_note_error_msg(g_last_error, sizeof(g_last_error), "device reports an empty userspace VA range");
        goto fail;
    }
    dev->va_base = dinfo.virtual_address_offset;
    dev->va_size = dinfo.virtual_address_max -
                   dinfo.virtual_address_offset;
    vbs_drv_status_t st = vbs_drv_va_init(&dev->va_space, dev->va_base,
                                          dev->va_size);
    if (st != VBS_DRV_OK) goto fail;

     


    uint64_t ib_align = ad->ib_start_align > VBS_DRV_RDNA2_PAGE_SIZE
        ? ad->ib_start_align : VBS_DRV_RDNA2_PAGE_SIZE;
    st = rdna2_create_buffer(ad, dev, VBS_DRV_RDNA2_IB_BYTES,
                           AMDGPU_GEM_DOMAIN_GTT,
                           AMDGPU_GEM_CREATE_CPU_ACCESS_REQUIRED,
                           ib_align, true, &ad->ib);
    if (st != VBS_DRV_OK) goto fail;
    return VBS_DRV_OK;

fail:
     
    if (ad->ctx_id != 0) {
        union drm_amdgpu_ctx ctx_free;
        memset(&ctx_free, 0, sizeof(ctx_free));
        ctx_free.in.op = AMDGPU_CTX_OP_FREE_CTX;
        ctx_free.in.ctx_id = ad->ctx_id;
        vbs_drv_ioctl(ad->fd, DRM_IOCTL_AMDGPU_CTX, &ctx_free);
        ad->ctx_id = 0;
    }
    rdna2_destroy_buffer(ad, dev, &ad->ib);
    if (ad->fd >= 0) close(ad->fd);
    free(ad);
    dev->vendor = NULL;
    return VBS_DRV_ERR_NO_DEVICE;
}

static void rdna2_close(vbs_drv_device_t *dev) {
    if (!dev || !dev->vendor) return;
    rdna2_dev_t *ad = (rdna2_dev_t *)dev->vendor;
    rdna2_destroy_buffer(ad, dev, &ad->ib);
    if (ad->ctx_id != 0 && ad->fd >= 0) {
        union drm_amdgpu_ctx ctx;
        memset(&ctx, 0, sizeof(ctx));
        ctx.in.op = AMDGPU_CTX_OP_FREE_CTX;
        ctx.in.ctx_id = ad->ctx_id;
        vbs_drv_ioctl(ad->fd, DRM_IOCTL_AMDGPU_CTX, &ctx);
        ad->ctx_id = 0;
    }
    if (ad->fd >= 0) close(ad->fd);
    free(ad);
    dev->vendor = NULL;
}

 
 
 

static vbs_drv_status_t rdna2_alloc_buffer(vbs_drv_device_t *dev,
                                         size_t size, uint32_t flags,
                                         vbs_drv_buffer_t *buf) {
    if (!dev || !dev->vendor || !buf || size == 0)
        return VBS_DRV_ERR_INVALID_ARG;
    rdna2_dev_t *ad = (rdna2_dev_t *)dev->vendor;
    if (ad->fd < 0) return VBS_DRV_ERR_NOT_READY;
    bool host_visible = (flags & VBS_DRV_BUF_HOST_VISIBLE) != 0;
    bool device_local = (flags & VBS_DRV_BUF_DEVICE_LOCAL) != 0;
     



    uint64_t domains;
    uint64_t domain_flags = 0;
    if (host_visible && device_local) {
        domains = AMDGPU_GEM_DOMAIN_VRAM | AMDGPU_GEM_DOMAIN_GTT;
        domain_flags = AMDGPU_GEM_CREATE_CPU_ACCESS_REQUIRED;
    } else if (host_visible) {
        domains = AMDGPU_GEM_DOMAIN_GTT;
        domain_flags = AMDGPU_GEM_CREATE_CPU_ACCESS_REQUIRED;
    } else if (device_local) {
        domains = AMDGPU_GEM_DOMAIN_VRAM | AMDGPU_GEM_DOMAIN_GTT;
        domain_flags = AMDGPU_GEM_CREATE_NO_CPU_ACCESS;
    } else {
        domains = AMDGPU_GEM_DOMAIN_VRAM | AMDGPU_GEM_DOMAIN_GTT;
    }
    rdna2_buf_t *ab = (rdna2_buf_t *)calloc(1, sizeof(rdna2_buf_t));
    if (!ab) return VBS_DRV_ERR_NO_MEMORY;
    vbs_drv_status_t st = rdna2_create_buffer(ad, dev, size, domains,
                                            domain_flags,
                                            VBS_DRV_RDNA2_PAGE_SIZE,
                                            host_visible, ab);
    if (st != VBS_DRV_OK) {
        free(ab);
        return st;
    }
    buf->size = size;
    buf->alloc_size = ab->alloc_size;
    buf->gpu_va = ab->va;
    buf->host_ptr = ab->host_ptr;
    buf->flags = flags;
    buf->vendor = ab;
    return VBS_DRV_OK;
}

static void rdna2_free_buffer(vbs_drv_buffer_t *buf) {
    if (!buf || !buf->vendor) return;
    rdna2_buf_t *ab = (rdna2_buf_t *)buf->vendor;
    rdna2_dev_t *ad = buf->device ? (rdna2_dev_t *)buf->device->vendor
                                : NULL;
    if (ad) rdna2_destroy_buffer(ad, buf->device, ab);
    free(ab);
    buf->vendor = NULL;
    buf->host_ptr = NULL;
    buf->gpu_va = 0;
}

static vbs_drv_status_t rdna2_map_buffer(vbs_drv_buffer_t *buf) {
     

    if (!buf) return VBS_DRV_ERR_INVALID_ARG;
    return buf->host_ptr ? VBS_DRV_OK : VBS_DRV_ERR_NOT_SUPPORTED;
}

static void rdna2_unmap_buffer(vbs_drv_buffer_t *buf) {
    (void)buf;  
}

 
 
 

 

static uint64_t rdna2_wait_deadline_ns(uint32_t timeout_ms) {
    if (timeout_ms == 0) return UINT64_MAX;
    struct timespec now;
    if (clock_gettime(CLOCK_MONOTONIC, &now) != 0) return UINT64_MAX;
    uint64_t now_ns = (uint64_t)now.tv_sec * 1000000000u +
                      (uint64_t)now.tv_nsec;
    uint64_t add_ns = (uint64_t)timeout_ms * 1000000u;
    if (now_ns > UINT64_MAX - add_ns) return UINT64_MAX;
    return now_ns + add_ns;
}

 

static vbs_drv_status_t rdna2_wait_seqno(rdna2_dev_t *ad, uint64_t seqno,
                                       uint32_t timeout_ms) {
    union drm_amdgpu_wait_cs wait;
    memset(&wait, 0, sizeof(wait));
    wait.in.handle = seqno;
    wait.in.timeout = rdna2_wait_deadline_ns(timeout_ms);
    wait.in.ip_type = AMDGPU_HW_IP_COMPUTE;
    wait.in.ip_instance = 0;
    wait.in.ring = ad->ring;
    wait.in.ctx_id = ad->ctx_id;
    int r = vbs_drv_ioctl(ad->fd, DRM_IOCTL_AMDGPU_WAIT_CS, &wait);
    if (r == -ETIME) return VBS_DRV_ERR_TIMEOUT;
    if (r != 0) {
        vbs_drv_note_error(g_last_error, sizeof(g_last_error), "DRM_IOCTL_AMDGPU_WAIT_CS", -r);
        return VBS_DRV_ERR_IO;
    }
     
    return wait.out.status == 0 ? VBS_DRV_OK : VBS_DRV_ERR_TIMEOUT;
}

 



static vbs_drv_status_t rdna2_submit_ib(rdna2_dev_t *ad,
                                      const vbs_drv_cmdbuf_t *cb,
                                      const uint32_t *extra_bos,
                                      size_t extra_count,
                                      vbs_drv_fence_t *fence_out) {
    size_t bytes = cb->count * sizeof(uint32_t);
    if (bytes > VBS_DRV_RDNA2_IB_BYTES) return VBS_DRV_ERR_INVALID_ARG;
    if (extra_count > VBS_DRV_RDNA2_MAX_SUBMIT_BOS - 1)
        return VBS_DRV_ERR_INVALID_ARG;
     

    if (ad->last_fence != VBS_DRV_FENCE_NONE) {
        vbs_drv_status_t st =
            rdna2_wait_seqno(ad, ad->last_fence - 1, 0);
        ad->last_fence = VBS_DRV_FENCE_NONE;
        if (st != VBS_DRV_OK) return st;
    }
     

    memcpy(ad->ib.host_ptr, cb->words, bytes);
    size_t padded = bytes;
    if (ad->ib_size_align > 1) {
        size_t rem = padded % ad->ib_size_align;
        if (rem != 0) padded += ad->ib_size_align - rem;
    }
    if (padded > VBS_DRV_RDNA2_IB_BYTES) return VBS_DRV_ERR_INVALID_ARG;
    uint32_t *fill = (uint32_t *)((uint8_t *)ad->ib.host_ptr + bytes);
    for (size_t i = bytes / 4; i < padded / 4; i++)
        fill[i - bytes / 4] = VBS_DRV_RDNA2_PM4_TYPE2_FILLER;

     


    struct drm_amdgpu_bo_list_entry entries[VBS_DRV_RDNA2_MAX_SUBMIT_BOS];
    memset(entries, 0, sizeof(entries));
    entries[0].bo_handle = ad->ib.handle;
    entries[0].bo_priority = 0;
    for (size_t i = 0; i < extra_count; i++) {
        entries[1 + i].bo_handle = extra_bos[i];
        entries[1 + i].bo_priority = 0;
    }
    union drm_amdgpu_bo_list bo_list;
    memset(&bo_list, 0, sizeof(bo_list));
    bo_list.in.operation = AMDGPU_BO_LIST_OP_CREATE;
    bo_list.in.bo_number = (uint32_t)(1 + extra_count);
    bo_list.in.bo_info_size =
        (uint32_t)sizeof(struct drm_amdgpu_bo_list_entry);
    bo_list.in.bo_info_ptr = (uint64_t)(uintptr_t)entries;
    int r = vbs_drv_ioctl(ad->fd, DRM_IOCTL_AMDGPU_BO_LIST, &bo_list);
    if (r != 0) {
        vbs_drv_note_error(g_last_error, sizeof(g_last_error), "DRM_IOCTL_AMDGPU_BO_LIST (CREATE)", -r);
        return VBS_DRV_ERR_IO;
    }
    uint32_t list_handle = bo_list.out.list_handle;

     









    struct drm_amdgpu_cs_chunk_ib ib_chunk;
    memset(&ib_chunk, 0, sizeof(ib_chunk));
    ib_chunk.flags = 0;
    ib_chunk.va_start = ad->ib.va;
    ib_chunk.ib_bytes = (uint32_t)padded;
    ib_chunk.ip_type = AMDGPU_HW_IP_COMPUTE;
    ib_chunk.ip_instance = 0;
    ib_chunk.ring = ad->ring;

    uint32_t handles[VBS_DRV_RDNA2_MAX_SUBMIT_BOS];
    for (size_t i = 0; i < 1 + extra_count; i++)
        handles[i] = entries[i].bo_handle;

    struct drm_amdgpu_cs_chunk chunks[2];
    memset(chunks, 0, sizeof(chunks));
    chunks[0].chunk_id = AMDGPU_CHUNK_ID_IB;
    chunks[0].length_dw =
        (uint32_t)(sizeof(ib_chunk) / sizeof(uint32_t));
    chunks[0].chunk_data = (uint64_t)(uintptr_t)&ib_chunk;
    chunks[1].chunk_id = AMDGPU_CHUNK_ID_BO_HANDLES;
    chunks[1].length_dw = (uint32_t)(1 + extra_count);
    chunks[1].chunk_data = (uint64_t)(uintptr_t)handles;
    uint64_t chunk_ptrs[2] = {
        (uint64_t)(uintptr_t)&chunks[0],
        (uint64_t)(uintptr_t)&chunks[1],
    };

    union drm_amdgpu_cs cs;
    memset(&cs, 0, sizeof(cs));
    cs.in.ctx_id = ad->ctx_id;
    cs.in.bo_list_handle = list_handle;
    cs.in.num_chunks = 2;
    cs.in.flags = 0;
    cs.in.chunks = (uint64_t)(uintptr_t)chunk_ptrs;
    r = vbs_drv_ioctl(ad->fd, DRM_IOCTL_AMDGPU_CS, &cs);
    uint64_t seqno = cs.out.handle;
     

    union drm_amdgpu_bo_list bo_list_free;
    memset(&bo_list_free, 0, sizeof(bo_list_free));
    bo_list_free.in.operation = AMDGPU_BO_LIST_OP_DESTROY;
    bo_list_free.in.list_handle = list_handle;
    vbs_drv_ioctl(ad->fd, DRM_IOCTL_AMDGPU_BO_LIST, &bo_list_free);
    if (r != 0) {
        vbs_drv_note_error(g_last_error, sizeof(g_last_error), "DRM_IOCTL_AMDGPU_CS", -r);
        return VBS_DRV_ERR_IO;
    }
     

    *fence_out = (vbs_drv_fence_t)(seqno + 1);
    ad->last_fence = *fence_out;
    return VBS_DRV_OK;
}

static vbs_drv_status_t rdna2_submit(vbs_drv_device_t *dev,
                                   const vbs_drv_cmdbuf_t *cb,
                                   vbs_drv_fence_t *fence_out) {
    if (!dev || !dev->vendor || !cb || !cb->words || cb->count == 0 ||
        !fence_out)
        return VBS_DRV_ERR_INVALID_ARG;
    rdna2_dev_t *ad = (rdna2_dev_t *)dev->vendor;
    if (ad->fd < 0 || ad->ib.handle == 0 || !ad->ib.host_ptr)
        return VBS_DRV_ERR_NOT_READY;
    *fence_out = VBS_DRV_FENCE_NONE;
     


    return rdna2_submit_ib(ad, cb, NULL, 0, fence_out);
}

static vbs_drv_status_t rdna2_fence_wait(vbs_drv_device_t *dev,
                                       vbs_drv_fence_t fence,
                                       uint32_t timeout_ms) {
    if (!dev || !dev->vendor) return VBS_DRV_ERR_INVALID_ARG;
    if (fence == VBS_DRV_FENCE_NONE) return VBS_DRV_OK;
    rdna2_dev_t *ad = (rdna2_dev_t *)dev->vendor;
    if (ad->fd < 0) return VBS_DRV_ERR_NOT_READY;
    return rdna2_wait_seqno(ad, fence - 1, timeout_ms);
}

static void rdna2_fence_free(vbs_drv_device_t *dev, vbs_drv_fence_t fence) {
     
    (void)dev; (void)fence;
}

 
 
 

static vbs_drv_status_t rdna2_launch(vbs_drv_device_t *dev,
                                   const vbs_drv_launch_desc_t *desc) {
    if (!dev || !dev->vendor || !desc)
        return VBS_DRV_ERR_INVALID_ARG;
    rdna2_dev_t *ad = (rdna2_dev_t *)dev->vendor;
    if (ad->fd < 0 || ad->ib.handle == 0 || !ad->ib.host_ptr)
        return VBS_DRV_ERR_NOT_READY;
     
    vbs_drv_cmdbuf_t cb;
    vbs_drv_status_t st = vbs_drv_cmdbuf_init(&cb, 1024);
    if (st != VBS_DRV_OK) return st;
    st = vbs_drv_rdna2_build_launch_ib(desc, &cb);
    if (st != VBS_DRV_OK) {
        vbs_drv_cmdbuf_free(&cb);
        return st;
    }
     

    uint32_t extra[VBS_DRV_RDNA2_MAX_SUBMIT_BOS - 1];
    size_t n_extra = 0;
    extra[n_extra++] = ((rdna2_buf_t *)desc->code->vendor)->handle;
    for (uint32_t i = 0; i < desc->const_buf_count; i++)
        extra[n_extra++] =
            ((rdna2_buf_t *)desc->const_bufs[i]->vendor)->handle;
    vbs_drv_fence_t fence = VBS_DRV_FENCE_NONE;
    st = rdna2_submit_ib(ad, &cb, extra, n_extra, &fence);
    vbs_drv_cmdbuf_free(&cb);
    if (st != VBS_DRV_OK) return st;
     
    return rdna2_wait_seqno(ad, fence - 1,
                          VBS_DRV_RDNA2_LAUNCH_TIMEOUT_MS);
}

static vbs_drv_status_t rdna2_synchronize(vbs_drv_device_t *dev) {
    if (!dev || !dev->vendor) return VBS_DRV_ERR_INVALID_ARG;
    rdna2_dev_t *ad = (rdna2_dev_t *)dev->vendor;
    if (ad->fd < 0) return VBS_DRV_ERR_NOT_READY;
     

    return rdna2_wait_seqno(ad, ~0ULL, 0);
}

static const vbs_drv_ops_t g_rdna2_ops = {
    .name = "rdna2",
    .probe = rdna2_probe,
    .open = rdna2_open,
    .close = rdna2_close,
    .alloc_buffer = rdna2_alloc_buffer,
    .free_buffer = rdna2_free_buffer,
    .map_buffer = rdna2_map_buffer,
    .unmap_buffer = rdna2_unmap_buffer,
    .cpu_begin = NULL,  
    .cpu_end = NULL,
    .submit = rdna2_submit,
    .fence_wait = rdna2_fence_wait,
    .fence_free = rdna2_fence_free,
    .launch = rdna2_launch,
    .synchronize = rdna2_synchronize,
};

vbs_drv_status_t vbs_drv_rdna2_register(void) {
    return vbs_drv_register_ops(&g_rdna2_ops);
}

#else  
 

static char g_fallback_err[] = "native RDNA 2 driver needs Linux + amdgpu DRM";

const char *vbs_drv_rdna2_last_error(void) { return g_fallback_err; }

vbs_drv_status_t vbs_drv_rdna2_register(void) {
    return vbs_drv_register_ops(vbs_drv_unavailable_ops("rdna2"));
}

#endif  
