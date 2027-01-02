#ifndef VBS_TRAIN_H
#define VBS_TRAIN_H

#include <stddef.h>
#include <stdbool.h>

 















typedef struct {
    size_t vocab;
    float *bias;
} vbs_adapter_t;

vbs_adapter_t *vbs_adapter_create(size_t vocab);
void vbs_adapter_free(vbs_adapter_t *a);
bool vbs_adapter_save(const vbs_adapter_t *a, const char *path);
bool vbs_adapter_load(vbs_adapter_t *a, const char *path);
void vbs_adapter_apply(const vbs_adapter_t *a, float *logits);
double vbs_train_bias_step(vbs_adapter_t *a, const float *base_logits,
                           size_t target, float lr, double *prob_out);

 


double vbs_train_linear_step(float *W, float *b, size_t vocab, size_t hidden,
                             const float *h, size_t target, float lr);

#endif  
