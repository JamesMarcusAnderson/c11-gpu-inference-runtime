 
































#ifndef VBS_FUSE_H
#define VBS_FUSE_H

#include "vbs_model.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

 



typedef void (*vbs_fused_ffn_fn)(const uint8_t *gate_w, const uint8_t *up_w,
                                 size_t ffn, size_t emb,
                                 const int8_t *xq, const float *qd,
                                 const float *qsum, float *hidden);

 


vbs_fused_ffn_fn vbs_fuse_lookup(vbs_model_type_t type, size_t emb, size_t ffn);

 


void vbs_fuse_set_enabled(bool on);

 




bool vbs_fuse_build_and_load(const char *model_path, const char *cache_dir,
                             char *err, size_t err_cap);

 
bool vbs_fuse_cache_hit(void);
const char *vbs_fuse_loaded_path(void);
double vbs_fuse_build_seconds(void);
double vbs_fuse_verify_max_rel_err(void);

void vbs_fuse_unload(void);

#ifdef __cplusplus
}
#endif

#endif  
