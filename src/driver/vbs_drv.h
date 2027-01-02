 


































 



#ifndef VBS_DRV_H
#define VBS_DRV_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

 
 
 

typedef enum {
    VBS_DRV_OK = 0,
    VBS_DRV_ERR_NO_DEVICE,     
    VBS_DRV_ERR_NO_MEMORY,     
    VBS_DRV_ERR_NOT_SUPPORTED, 
    VBS_DRV_ERR_IO,            
    VBS_DRV_ERR_INVALID_ARG,   
    VBS_DRV_ERR_TIMEOUT,       
    VBS_DRV_ERR_BUSY,          
    VBS_DRV_ERR_NOT_READY,     
    VBS_DRV_ERR_HW_FAULT       
} vbs_drv_status_t;

 
const char *vbs_drv_status_string(vbs_drv_status_t st);

 
 
 

typedef struct {
    char     name[128];        
    uint16_t pci_vendor_id;    
    uint16_t pci_device_id;    
    uint32_t chipset_id;       
    uint64_t memory_bytes;     
    uint32_t compute_units;    
    uint32_t max_push_count;   
} vbs_drv_device_info_t;

 
 
 
 
 
 
 
 
 

#define VBS_DRV_VA_MAX_BLOCKS 512

typedef struct {
    uint64_t base;
    uint64_t size;
    struct {
        uint64_t addr;
        uint64_t size;
    } free_blocks[VBS_DRV_VA_MAX_BLOCKS];
    size_t free_count;
    bool   ready;
} vbs_drv_va_space_t;

 

vbs_drv_status_t vbs_drv_va_init(vbs_drv_va_space_t *va,
                                 uint64_t base, uint64_t size);

 
vbs_drv_status_t vbs_drv_va_alloc(vbs_drv_va_space_t *va, uint64_t size,
                                  uint64_t align, uint64_t *out_addr);

 


vbs_drv_status_t vbs_drv_va_free(vbs_drv_va_space_t *va,
                                 uint64_t addr, uint64_t size);

 
 
 

#define VBS_DRV_BUF_HOST_VISIBLE (1u << 0)  
#define VBS_DRV_BUF_DEVICE_LOCAL (1u << 1)  

typedef struct vbs_drv_device vbs_drv_device_t;
typedef struct vbs_drv_buffer vbs_drv_buffer_t;

struct vbs_drv_buffer {
    vbs_drv_device_t *device;
    size_t   size;         
    size_t   alloc_size;   
    uint64_t gpu_va;       
    void    *host_ptr;     
    uint32_t flags;        
    void    *vendor;       
};

 
 
 

typedef struct {
    uint32_t *words;
    size_t    count;
    size_t    capacity;
} vbs_drv_cmdbuf_t;

vbs_drv_status_t vbs_drv_cmdbuf_init(vbs_drv_cmdbuf_t *cb,
                                     size_t capacity_words);
void             vbs_drv_cmdbuf_free(vbs_drv_cmdbuf_t *cb);
vbs_drv_status_t vbs_drv_cmdbuf_push(vbs_drv_cmdbuf_t *cb, uint32_t word);
vbs_drv_status_t vbs_drv_cmdbuf_push_many(vbs_drv_cmdbuf_t *cb,
                                          const uint32_t *words, size_t n);
void             vbs_drv_cmdbuf_reset(vbs_drv_cmdbuf_t *cb);

 
 
 
 
 
 
 
 
 

#define VBS_DRV_MAX_CONST_BUFFERS 8

typedef struct {
    vbs_drv_buffer_t *code;         
    uint64_t          code_offset;  
    uint32_t          code_size;    
    uint32_t          register_count;    
    uint32_t          shared_mem_bytes;  
    uint32_t          barrier_count;     
    uint32_t          grid_x, grid_y, grid_z;
    uint32_t          block_x, block_y, block_z;
    vbs_drv_buffer_t *const_bufs[VBS_DRV_MAX_CONST_BUFFERS];
    uint32_t          const_buf_count;   
     



    vbs_drv_buffer_t *sem_buf;
    uint64_t          sem_offset;
    uint32_t          sem_payload;
    bool              use_semaphore;
} vbs_drv_launch_desc_t;

 
 
 

 

typedef uint64_t vbs_drv_fence_t;
#define VBS_DRV_FENCE_NONE ((vbs_drv_fence_t)0)

typedef struct vbs_drv_ops {
     
    const char *name;

     


    vbs_drv_status_t (*probe)(vbs_drv_device_info_t *infos, size_t cap,
                              size_t *count);

     




    vbs_drv_status_t (*open)(size_t index, vbs_drv_device_t *dev);

     

    void (*close)(vbs_drv_device_t *dev);

     

    vbs_drv_status_t (*alloc_buffer)(vbs_drv_device_t *dev, size_t size,
                                     uint32_t flags, vbs_drv_buffer_t *buf);

     
    void (*free_buffer)(vbs_drv_buffer_t *buf);

     

    vbs_drv_status_t (*map_buffer)(vbs_drv_buffer_t *buf);
    void (*unmap_buffer)(vbs_drv_buffer_t *buf);

     

    vbs_drv_status_t (*cpu_begin)(vbs_drv_buffer_t *buf, bool for_write);
    void (*cpu_end)(vbs_drv_buffer_t *buf);

     


    vbs_drv_status_t (*submit)(vbs_drv_device_t *dev,
                               const vbs_drv_cmdbuf_t *cb,
                               vbs_drv_fence_t *fence_out);

     
    vbs_drv_status_t (*fence_wait)(vbs_drv_device_t *dev,
                                   vbs_drv_fence_t fence,
                                   uint32_t timeout_ms);
    void (*fence_free)(vbs_drv_device_t *dev, vbs_drv_fence_t fence);

     


    vbs_drv_status_t (*launch)(vbs_drv_device_t *dev,
                               const vbs_drv_launch_desc_t *desc);

     
    vbs_drv_status_t (*synchronize)(vbs_drv_device_t *dev);
} vbs_drv_ops_t;

 
 
 

struct vbs_drv_device {
    const vbs_drv_ops_t *ops;
    vbs_drv_device_info_t info;
    void *vendor;               
    uint64_t va_base;           
    uint64_t va_size;           
    vbs_drv_va_space_t va_space;
};

 
 
 

 

#define VBS_DRV_MAX_VENDORS 8
vbs_drv_status_t vbs_drv_register_ops(const vbs_drv_ops_t *ops);

 
 
 
 
 
 
 
 
 
 
 
 

 






const vbs_drv_ops_t *vbs_drv_unavailable_ops(const char *family);

 

int vbs_drv_ioctl(int fd, unsigned long req, void *arg);

 


void vbs_drv_note_error(char *buf, size_t cap, const char *what,
                        int errnum);

 
void vbs_drv_note_error_msg(char *buf, size_t cap, const char *msg);

 

void vbs_drv_gem_close(int fd, uint32_t handle);

 


vbs_drv_status_t vbs_drv_drop_failed_buffer(vbs_drv_buffer_t *buf,
                                            void *vendor_shell,
                                            vbs_drv_status_t st);

 

vbs_drv_status_t vbs_drv_syncobj_create(int fd, uint32_t *handle_out,
                                        char *err_buf, size_t err_cap);

 


vbs_drv_status_t vbs_drv_syncobj_wait(int fd, uint32_t handle,
                                      uint32_t timeout_ms,
                                      char *err_buf, size_t err_cap);

 
void vbs_drv_syncobj_destroy(int fd, uint32_t handle);

 



typedef bool (*vbs_drv_node_check_t)(int fd, vbs_drv_device_info_t *info,
                                     void *ctx);

 
#define VBS_DRV_NODE_PATH_LEN 64

 






vbs_drv_status_t vbs_drv_scan_render_nodes(
    int first_node, int node_count, const char *driver_name,
    vbs_drv_node_check_t check, void *ctx,
    vbs_drv_device_info_t *infos, size_t cap, size_t *count,
    char (*node_paths)[VBS_DRV_NODE_PATH_LEN]);

 




#define VBS_DRV_MAX_DEVICES 16
vbs_drv_status_t vbs_drv_probe_all(vbs_drv_device_info_t *infos, size_t cap,
                                   size_t *count);

 

vbs_drv_status_t vbs_drv_open(size_t index, vbs_drv_device_t **dev_out);

 
void vbs_drv_close(vbs_drv_device_t *dev);

 
vbs_drv_status_t vbs_drv_alloc_buffer(vbs_drv_device_t *dev, size_t size,
                                      uint32_t flags, vbs_drv_buffer_t **out);
void             vbs_drv_free_buffer(vbs_drv_buffer_t *buf);
vbs_drv_status_t vbs_drv_map_buffer(vbs_drv_buffer_t *buf);
void             vbs_drv_unmap_buffer(vbs_drv_buffer_t *buf);
vbs_drv_status_t vbs_drv_cpu_begin(vbs_drv_buffer_t *buf, bool for_write);
void             vbs_drv_cpu_end(vbs_drv_buffer_t *buf);

 


vbs_drv_status_t vbs_drv_copy_to_device(vbs_drv_buffer_t *dst,
                                        const void *src, size_t bytes);
vbs_drv_status_t vbs_drv_copy_to_host(void *dst,
                                      const vbs_drv_buffer_t *src,
                                      size_t bytes);

 
vbs_drv_status_t vbs_drv_submit(vbs_drv_device_t *dev,
                                const vbs_drv_cmdbuf_t *cb,
                                vbs_drv_fence_t *fence_out);
vbs_drv_status_t vbs_drv_fence_wait(vbs_drv_device_t *dev,
                                    vbs_drv_fence_t fence,
                                    uint32_t timeout_ms);
void             vbs_drv_fence_free(vbs_drv_device_t *dev,
                                    vbs_drv_fence_t fence);

 
vbs_drv_status_t vbs_drv_submit_and_wait(vbs_drv_device_t *dev,
                                         const vbs_drv_cmdbuf_t *cb,
                                         uint32_t timeout_ms);

 





vbs_drv_status_t vbs_drv_validate_launch_desc(
    const vbs_drv_launch_desc_t *desc);

 



vbs_drv_status_t vbs_drv_validate_launch_semaphore(
    const vbs_drv_launch_desc_t *desc);

 


vbs_drv_status_t vbs_drv_launch_buffers_on_device(
    const vbs_drv_device_t *dev, const vbs_drv_launch_desc_t *desc);

 
vbs_drv_status_t vbs_drv_launch(vbs_drv_device_t *dev,
                                const vbs_drv_launch_desc_t *desc);

 
vbs_drv_status_t vbs_drv_synchronize(vbs_drv_device_t *dev);

#endif  
