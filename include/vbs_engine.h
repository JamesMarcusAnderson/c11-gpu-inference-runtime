 






#ifndef VBS_ENGINE_H
#define VBS_ENGINE_H

#include "vbs_model.h"
#include "vbs_graph.h"
#include "vbs_backend.h"
#include "vbs_slice_executor.h"
#include "vbs_profiler.h"
#include "vbs_fabric.h"
#include "vbs_planner.h"
#include "vbs_specializer.h"
#include "vbs_specializer_bridge.h"
#include "tokenizer.h"

#ifdef __cplusplus
extern "C" {
#endif

 
typedef enum {
    VBS_PGAE_IDLE = 0,
    VBS_PGAE_PREFILL = 1,
    VBS_PGAE_GENERATE = 2,
    VBS_PGAE_EXIT = 3
} vbs_pgae_state_t;

#define VBS_PGAE_EOS_NONE ((uint32_t)0xFFFFFFFFu)

 

typedef struct {
    volatile uint32_t state;
    volatile uint32_t current_token;
    volatile uint32_t position;
    volatile uint32_t max_tokens;
    volatile uint32_t vocab_size;
    volatile uint32_t eos_token_id;
    uint64_t generated_tokens_dev;
    uint64_t logits_dev;
} vbs_gpu_control_t;

typedef struct vbs_engine {
    vbs_model_t *model;
    vbs_graph_t *graph;
    const vbs_backend_ops_t *backend;

    vbs_system_profile_t *sys_profile;
    vbs_model_profile_t *model_profile;
    vbs_fabric_t *fabric;
    vbs_execution_plan_t *plan;

    vbs_specialized_binary_t *specialized;

    vbs_buffer_t *act_a;
    vbs_buffer_t *act_b;
    vbs_buffer_t *logits;
    vbs_buffer_t *kv_cache_k;
    vbs_buffer_t *kv_cache_v;
    size_t kv_ctx_capacity;  
    vbs_buffer_t *scratch[VBS_SCRATCH_COUNT];

    size_t n_devices;
    vbs_device_t **devices;
    vbs_slice_executor_t **executors;
    size_t window_bytes;

    tokenizer_t *tokenizer;

     
    vbs_buffer_t *autonomy_control_buffer;
    vbs_buffer_t *autonomy_tokens_buffer;
    vbs_gpu_control_t autonomy_control;
} vbs_engine_t;

#define VBS_MAX_LAYERS 512
extern float g_vbs_layer_energy[VBS_MAX_LAYERS];

 
































vbs_engine_t *vbs_engine_create(const char *model_path, size_t window_mib, char *err_buf, size_t err_cap);
void          vbs_engine_destroy(vbs_engine_t *engine);
void          vbs_engine_print_inspection(const vbs_engine_t *engine);
bool          vbs_engine_compile(vbs_engine_t *engine, char *err_buf, size_t err_cap);
bool          vbs_engine_forward(vbs_engine_t *engine, const uint32_t *tokens, size_t n_tokens, float *logits_out);

 




bool          vbs_engine_forward_autonomy(vbs_engine_t *e, const uint32_t *prompt_tokens, size_t n_prompt, size_t max_gen, uint32_t eos_token_id, uint32_t **out_tokens, size_t *out_n, bool *stopped_on_eos);

 






double        vbs_engine_evaluate_prompt_nll(vbs_engine_t *e, const uint32_t *prompt_tokens, size_t n_prompt, double *acc_out);
void          vbs_engine_mutate_layer(vbs_engine_t *e, size_t layer_index, float mutation_rate);
void          vbs_engine_reset_energy(void);
void          vbs_engine_recompile(vbs_engine_t *e, char *err_buf, size_t err_cap);

#ifdef __cplusplus
}
#endif

#endif  
