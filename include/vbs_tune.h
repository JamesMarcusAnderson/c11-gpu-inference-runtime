 




















#ifndef VBS_TUNE_H
#define VBS_TUNE_H

#include "vbs_preamble.h"
#include "vbs_hotpath.h"

VBS_EXTERN_C_BEGIN

 



bool vbs_tune_fingerprint(char *out, size_t cap);

typedef struct {
    char fingerprint[192];
     
    char best[VBS_HOT_NTYPES][64];
     
    double best_ns[VBS_HOT_NTYPES];
    uint64_t generated_unix;
} vbs_tune_profile_t;

void vbs_tune_profile_init(vbs_tune_profile_t *p);

 
bool vbs_tune_write_json(const vbs_tune_profile_t *p, const char *path);
bool vbs_tune_read_json(vbs_tune_profile_t *p, const char *path);
bool vbs_tune_parse_json(vbs_tune_profile_t *p, const char *json, size_t len);

 


bool vbs_tune_load_embedded(vbs_tune_profile_t *p, char *err, size_t err_cap);

 
bool vbs_tune_matches_machine(const vbs_tune_profile_t *p);

VBS_EXTERN_C_END

#endif  
