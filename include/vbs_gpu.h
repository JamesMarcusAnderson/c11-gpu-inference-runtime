#ifndef VBS_GPU_H
#define VBS_GPU_H

 













#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

 

const char *vbs_basalt_last_error(void);

 












int vbs_gpu_compile_kernel_source(const char *src, size_t src_len,
                                  uint32_t *kernel_out, size_t *out_words,
                                  char *err_out, size_t err_sz);

#ifdef __cplusplus
}
#endif

#endif  
