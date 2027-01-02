#ifndef VBS_LEARN_H
#define VBS_LEARN_H

#include <stddef.h>
#include <stdbool.h>

 














bool vbs_learn_append(const char *path, const char *prompt,
                      const char *correct);
double vbs_learn_recall(const char *path, const char *prompt,
                        char *out_correct, size_t out_cap);

#endif  
