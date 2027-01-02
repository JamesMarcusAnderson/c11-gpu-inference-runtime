 




























#ifndef VBS_HOTPATH_H
#define VBS_HOTPATH_H

#include "vbs_preamble.h"

VBS_EXTERN_C_BEGIN

#define VBS_HOT_ABI_VERSION 1
#define VBS_HOT_NTYPES 5

 





typedef struct {
    uint32_t abi_version;
    const char *name;
    void (*matvec_q8_0)(const uint8_t *w, size_t rows, size_t cols,
                        const int8_t *xq, const float *qd, float *y);
    void (*matvec_q4_0)(const uint8_t *w, size_t rows, size_t cols,
                        const int8_t *xq, const float *qd, float *y);
    void (*matvec_q4_1)(const uint8_t *w, size_t rows, size_t cols,
                        const int8_t *xq, const float *qd, const float *qsum,
                        float *y);
    void (*matvec_f32)(const float *w, size_t rows, size_t cols,
                       const float *x, float *y);
    void (*matvec_f16)(const uint16_t *w, size_t rows, size_t cols,
                       const float *x, float *y);
} vbs_hot_kernels_t;

 
const vbs_hot_kernels_t *vbs_hot_builtin(void);

 
const vbs_hot_kernels_t *vbs_hot_current(void);

 




bool vbs_hot_load(const char *path, char *err, size_t err_cap);

 

bool vbs_hot_rollback(char *err, size_t err_cap);

const char *vbs_hot_current_name(void);
const char *vbs_hot_current_path(void);  
bool vbs_hot_has_rollback(void);

 



typedef struct {
    uint64_t calls;
    uint64_t ns;
} vbs_hot_counter_t;

void vbs_hot_counters(vbs_hot_counter_t out[VBS_HOT_NTYPES]);
void vbs_hot_counters_reset(void);
const char *vbs_hot_type_name(int idx);

 
void vbs_hot_matvec_q8_0(const uint8_t *w, size_t rows, size_t cols,
                         const int8_t *xq, const float *qd, float *y);
void vbs_hot_matvec_q4_0(const uint8_t *w, size_t rows, size_t cols,
                         const int8_t *xq, const float *qd, float *y);
void vbs_hot_matvec_q4_1(const uint8_t *w, size_t rows, size_t cols,
                         const int8_t *xq, const float *qd, const float *qsum,
                         float *y);
void vbs_hot_matvec_f32(const float *w, size_t rows, size_t cols,
                        const float *x, float *y);
void vbs_hot_matvec_f16(const uint16_t *w, size_t rows, size_t cols,
                        const float *x, float *y);

 

bool vbs_hot_cpu_has_avx2(void);
bool vbs_hot_cpu_has_avx512f(void);

VBS_EXTERN_C_END

#endif  
