#ifndef VBS_AUTOTUNE_H
#define VBS_AUTOTUNE_H

#include <stddef.h>
#include <stdint.h>

 














typedef struct {
    char backend[32];
    int threads;
    size_t window_mib;
    int cores;
    uint64_t ram_bytes;
    double score_epochs_per_sec;
    char fingerprint[128];
} vbs_autotune_t;

int vbs_autotune_detect(vbs_autotune_t *cfg);
double vbs_autotune_benchmark(void);
int vbs_autotune_run(const char *config_path, vbs_autotune_t *out);
int vbs_autotune_load(const char *path, vbs_autotune_t *out);

#endif  
