 


















#ifndef VBS_F16_H
#define VBS_F16_H

#include <stdint.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

 
static inline float vbs_f16_to_f32(uint16_t h) {
    uint32_t sign = (uint32_t)(h & 0x8000u) << 16;
    uint32_t exp_field = (h >> 10) & 0x1Fu;
    uint32_t frac = h & 0x3FFu;
    uint32_t out;

    if (exp_field == 0x1Fu) {
         
        out = sign | 0x7F800000u | (frac << 13);
    } else if (exp_field == 0) {
        if (frac == 0) {
            out = sign;  
        } else {
             




            int shift = 0;
            uint32_t m = frac;
            while ((m & 0x400u) == 0) {
                m <<= 1;
                shift++;
            }
            out = sign | ((uint32_t)(127 - 14 - shift) << 23) |
                  ((m & 0x3FFu) << 13);
        }
    } else {
         
        out = sign | ((exp_field - 15u + 127u) << 23) | (frac << 13);
    }
    float f;
    memcpy(&f, &out, 4);
    return f;
}

 
static inline uint16_t vbs_f32_to_f16(float f) {
    uint32_t x;
    memcpy(&x, &f, 4);
    uint32_t sign = (x >> 16) & 0x8000u;
    uint32_t biased = (x >> 23) & 0xFFu;
    uint32_t frac = x & 0x7FFFFFu;

    if (biased == 0xFFu) {
         
        return (uint16_t)(sign | 0x7C00u | (frac ? 1u : 0u));
    }

     
    int32_t exp = (int32_t)biased - 127 + 15;
    if (exp >= 0x1F) {
        return (uint16_t)(sign | 0x7C00u);  
    }
    if (exp <= 0) {
        if (exp < -10) return (uint16_t)sign;  
         



        uint32_t m = frac | 0x800000u;
        uint32_t shift = (uint32_t)(14 - exp);
        uint32_t q = (m + (1u << (shift - 1))) >> shift;
        if (q >= 0x400u) return (uint16_t)(sign | 0x0400u);
        return (uint16_t)(sign | q);
    }

     


    uint32_t rounded = frac + 0xFFFu + ((frac >> 13) & 1u);
    if (rounded & 0x800000u) {
        rounded = 0;
        exp += 1;
    }
    if (exp >= 0x1F) return (uint16_t)(sign | 0x7C00u);
    return (uint16_t)(sign | ((uint32_t)exp << 10) | (rounded >> 13));
}

#ifdef __cplusplus
}
#endif

#endif  
