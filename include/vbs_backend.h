 








#ifndef VBS_BACKEND_H
#define VBS_BACKEND_H

#include "vbs_model.h"
#include "vbs_graph.h"
#include <stddef.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

 







typedef enum {
    VBS_BACKEND_ONYX,
    VBS_BACKEND_FLINT,
    VBS_BACKEND_SLATE,
    VBS_BACKEND_CPU,
    VBS_BACKEND_BASALT,
    VBS_BACKEND_NATIVE
} vbs_backend_type_t;

typedef struct vbs_device vbs_device_t;
typedef struct vbs_buffer vbs_buffer_t;

 

struct vbs_device {
    char name[128];
    vbs_backend_type_t type;
    uint64_t max_working_set_bytes;
    uint64_t max_buffer_bytes;
    void *internal_handle;
};

 


struct vbs_buffer {
    void *internal_handle;
    void *host_ptr;
    size_t size;
    vbs_device_t *device;
};

 











typedef enum { VBS_ARG_BUFFER = 0, VBS_ARG_SCALAR = 1 } vbs_arg_tag_t;

typedef struct {
    vbs_arg_tag_t tag;
    const void *value;  
    size_t size;        
} vbs_arg_t;

 
static inline vbs_arg_t vbs_arg_buf(const void *h) {
    vbs_arg_t a = { VBS_ARG_BUFFER, h, 0 };
    return a;
}
static inline vbs_arg_t vbs_arg_u32(uint32_t *v) {
    vbs_arg_t a = { VBS_ARG_SCALAR, v, sizeof(uint32_t) };
    return a;
}
static inline vbs_arg_t vbs_arg_f32(float *v) {
    vbs_arg_t a = { VBS_ARG_SCALAR, v, sizeof(float) };
    return a;
}

 



typedef struct {
    void *native;
    vbs_op_kind_t kind;
} vbs_prim_pipeline_t;

 
typedef struct vbs_backend_ops {
    bool (*init)(void);
    size_t (*get_device_count)(void);
    vbs_device_t *(*get_device)(size_t index);

    vbs_buffer_t *(*alloc_buffer)(vbs_device_t *dev, size_t bytes, bool shared);
    void (*free_buffer)(vbs_buffer_t *buf);
    bool (*copy_to_device)(vbs_buffer_t *dst, const void *src, size_t bytes);
    bool (*copy_to_host)(void *dst, const vbs_buffer_t *src, size_t bytes);

    void *(*compile_linear_pipeline)(vbs_device_t *dev, vbs_model_type_t type, char *err_buf, size_t err_cap);
    void *(*compile_embed_pipeline)(vbs_device_t *dev, vbs_model_type_t type, char *err_buf, size_t err_cap);
    void *(*compile_primitive_pipeline)(vbs_device_t *dev, vbs_op_kind_t kind, char *err_buf, size_t err_cap);

    bool (*dispatch_linear_tile)(
        vbs_device_t *dev, void *pipeline,
        vbs_buffer_t *weight_private, vbs_buffer_t *weight_stage, size_t copied_bytes,
        vbs_buffer_t *input, vbs_buffer_t *output,
        uint32_t cols, uint32_t rows, uint32_t col_offset, uint32_t row_offset,
        bool accumulate
    );

    bool (*dispatch_primitive)(
        vbs_device_t *dev, void *pipeline,
        const vbs_arg_t *args, size_t n_args,
        size_t grid_x, size_t block_x
    );

    void (*synchronize_device)(vbs_device_t *dev);

     




    bool (*launch_persistent_kernel)(vbs_device_t *dev, void *pipeline, vbs_buffer_t *control_buffer);
} vbs_backend_ops_t;

 
extern const vbs_backend_ops_t g_vbs_flint_backend;
extern const vbs_backend_ops_t g_vbs_slate_backend;
extern const vbs_backend_ops_t g_vbs_basalt_backend;
extern const vbs_backend_ops_t g_vbs_cpu_backend;
extern const vbs_backend_ops_t g_vbs_native_backend;
#if defined(VBS_ENABLE_ONYX) && VBS_ENABLE_ONYX
extern const vbs_backend_ops_t g_vbs_onyx_backend;
#endif

#ifdef __cplusplus
}
#endif

#endif  
