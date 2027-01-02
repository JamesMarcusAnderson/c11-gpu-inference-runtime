#ifndef VBS_SAMPLING_H
#define VBS_SAMPLING_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

 




typedef struct {
    float temperature;      
    int top_k;              
    float top_p;            
    float repeat_penalty;   
    int repeat_last_n;      
    uint64_t seed;          
    int seed_seeded;
    uint64_t seed_state[4];
} vbs_sampler_t;

 
void vbs_sampler_init(vbs_sampler_t *s);

 



void vbs_sampler_apply_penalty(const vbs_sampler_t *s,
                               const uint32_t *recent, size_t n_recent,
                               const float *logits, float *out, size_t vocab);

 

uint32_t vbs_sampler_sample(vbs_sampler_t *s,
                            const float *logits, size_t vocab,
                            const uint32_t *recent, size_t n_recent);

 
uint64_t vbs_rand_next(vbs_sampler_t *s);
float vbs_rand_float(vbs_sampler_t *s);  

#ifdef __cplusplus
}
#endif

#endif  
