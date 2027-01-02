 







#ifndef VBS_DEQUANT_H
#define VBS_DEQUANT_H

#include "vbs_model.h"
#include "vbs_f16.h"
#include <stddef.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

bool vbs_dequant_has_native_kernel(vbs_model_type_t t);
bool vbs_dequant_supported(vbs_model_type_t t);

 




int vbs_dequant_block(vbs_model_type_t type, const void *block, float *out_values);

 

void vbs_requant_q8_0_block(const float *values32, void *out_block);

 










 


typedef struct {
    const vbs_tensor_t *t;
    const void *src;
    vbs_model_type_t target;
    float scale;
    vbs_model_type_t *out_type;
    uint64_t *out_packed_row_bytes;
    uint64_t *out_total_bytes;
    char *err;
    size_t err_cap;
} vbs_dequant_request_t;

void *vbs_dequant_tensor(const vbs_dequant_request_t *req);

 

void *vbs_dequant_tensor_i8g(
    const vbs_tensor_t *t, const void *src, float scale,
    vbs_model_type_t *out_type, uint64_t *out_packed_row_bytes,
    uint64_t *out_total_bytes, char *err, size_t err_cap
);

 



double vbs_dequant_i8g_quality_ratio(const vbs_tensor_t *t, const void *src);

 



#ifdef __cplusplus
}
#endif

#endif  
