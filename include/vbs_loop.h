 






















#ifndef VBS_LOOP_H
#define VBS_LOOP_H

#include "vbs_preamble.h"
#include "vbs_hotpath.h"

VBS_EXTERN_C_BEGIN

 

typedef struct {
    const char *name;       
    const char *src_file;   
    const char *extra_flag;  
    bool needs_avx2;        
    bool optimizes[VBS_HOT_NTYPES];  
    const char *note;       
} vbs_candidate_t;

size_t vbs_loop_candidate_count(void);
const vbs_candidate_t *vbs_loop_candidate(size_t idx);

 

typedef struct { size_t rows, cols; } vbs_bench_shape_t;

 

















 



typedef struct {
    const char *so_path;
    const char *base_so_path;
    const vbs_bench_shape_t *shapes;
    size_t n_shapes;
    uint32_t time_mask;
    double *median_ns;
    double *base_ns;
    int *wins;
    bool *correct;
    char *err;
    size_t err_cap;
} vbs_bench_args_t;

int vbs_loop_bench_module(const vbs_bench_args_t *a);

 



int vbs_loop_bench_in_child(const vbs_bench_args_t *a);

 

typedef struct {
    const char *model_path;
    const uint32_t *prompt;
    size_t n_prompt;
    size_t n_tokens;         
    int max_iterations;      
    size_t tokens_per_iter;  
    const char *log_path;    
    const char *work_dir;    
    const char *repo_dir;    
    int poison;              
    int quiet;               
} vbs_loop_config_t;

typedef struct {
    int iterations_run;
    int accepted;
    int rejected;
    int swaps;
    int rollbacks;
    double best_ns;          
    char best_variant[64];
    char hotspot_type[16];
    uint32_t *tokens;        
    size_t n_tokens_generated;
    double tokens_per_sec;
} vbs_loop_result_t;

 



int vbs_loop_run(const vbs_loop_config_t *cfg, vbs_loop_result_t *res);

void vbs_loop_result_free(vbs_loop_result_t *res);

VBS_EXTERN_C_END

#endif  
