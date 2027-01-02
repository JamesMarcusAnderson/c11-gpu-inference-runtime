 














#include "../../include/vbs_compiler.h"
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>

#define KERNEL_MAGIC 0x07230203u
#define KERNEL_VER_MIN 0x00010000u    
#define KERNEL_VER_MAX 0x00010600u    
#define OPCODE_FUNCTION_END 56u

int vbs_kernel_validate(const uint32_t *words, size_t word_count,
                        char *err, size_t err_sz) {
     
    if (!words || word_count < 5) {
        snprintf(err, err_sz, "vbs_kernel_validate: too short (%zu words)",
                 word_count);
        return -1;
    }

    if (words[0] != KERNEL_MAGIC) {
        snprintf(err, err_sz,
                 "vbs_kernel_validate: bad magic 0x%08X (expected 0x%08X)",
                 words[0], KERNEL_MAGIC);
        return -1;
    }

    uint32_t version = words[1];
    if (version < KERNEL_VER_MIN || version > KERNEL_VER_MAX) {
        snprintf(err, err_sz,
                 "vbs_kernel_validate: unrecognised version 0x%08X", version);
        return -1;
    }

    if (words[3] == 0) {
        snprintf(err, err_sz, "vbs_kernel_validate: ID bound is zero");
        return -1;
    }

     



    bool saw_function_end = false;
    for (size_t pos = 5; pos < word_count;) {
        uint32_t first = words[pos];
        uint32_t length = first >> 16;
        uint32_t opcode = first & 0xFFFFu;
        if (length == 0) {
            snprintf(err, err_sz,
                     "vbs_kernel_validate: zero word-count at word %zu", pos);
            return -1;
        }
        if (pos + length > word_count) {
            snprintf(err, err_sz,
                     "vbs_kernel_validate: instruction at word %zu overruns buffer",
                     pos);
            return -1;
        }
        if (opcode == OPCODE_FUNCTION_END) saw_function_end = true;
        pos += length;
    }

    if (!saw_function_end) {
        snprintf(err, err_sz, "vbs_kernel_validate: OpFunctionEnd not found");
        return -1;
    }

    return 0;
}
