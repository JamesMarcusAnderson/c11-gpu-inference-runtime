 
















#ifndef VBS_CC_H
#define VBS_CC_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

 





int vbs_cc_compile_so(const char *cc, const char *src, const char *so,
                      const char *const *extra_argv, size_t n_extra,
                      char *err_out, size_t err_cap);

 
const char *vbs_cc_default(void);

#ifdef __cplusplus
}
#endif

#endif  
