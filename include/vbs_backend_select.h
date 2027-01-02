#ifndef VBS_BACKEND_SELECT_H
#define VBS_BACKEND_SELECT_H

#include "vbs_backend.h"
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

 













const vbs_backend_ops_t *vbs_backend_select(void);

 

const char *vbs_backend_name(const vbs_backend_ops_t *ops);

 

const char *vbs_backend_last_error(const vbs_backend_ops_t *ops);

 
bool vbs_backend_is_cpu(const vbs_backend_ops_t *ops);

 


void vbs_backend_probe_all(void);

 
const char *vbs_basalt_last_error(void);
const char *vbs_flint_last_error(void);
const char *vbs_slate_last_error(void);
const char *vbs_native_last_error(void);

#ifdef __cplusplus
}
#endif

#endif  
