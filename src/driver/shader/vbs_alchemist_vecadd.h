 





















































#ifndef VBS_ALCHEMIST_VECADD_H
#define VBS_ALCHEMIST_VECADD_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#include "vbs_alchemist_eu.h"

 
#define VBS_ALCHEMIST_VECADD_NUM_INSTS 21u
#define VBS_ALCHEMIST_VECADD_CODE_SIZE \
    (VBS_ALCHEMIST_VECADD_NUM_INSTS * 16u)   
#define VBS_ALCHEMIST_VECADD_ALIGN 64u       

 
#define VBS_ALCHEMIST_VECADD_R_R0       0u
#define VBS_ALCHEMIST_VECADD_R_LOCALID  1u
#define VBS_ALCHEMIST_VECADD_R_INLINE   2u
#define VBS_ALCHEMIST_VECADD_R_OFF      3u   
#define VBS_ALCHEMIST_VECADD_R_OFF_UQ   5u   
#define VBS_ALCHEMIST_VECADD_R_BASE     9u   
#define VBS_ALCHEMIST_VECADD_R_ADDR_A   13u  
#define VBS_ALCHEMIST_VECADD_R_ADDR_B   17u  
#define VBS_ALCHEMIST_VECADD_R_ADDR_C   21u  
#define VBS_ALCHEMIST_VECADD_R_DATA_A   25u  
#define VBS_ALCHEMIST_VECADD_R_DATA_B   27u  
#define VBS_ALCHEMIST_VECADD_R_DATA_C   29u  
#define VBS_ALCHEMIST_VECADD_R_EOT      112u
#define VBS_ALCHEMIST_VECADD_MAX_REG    112u

 
#define VBS_ALCHEMIST_VECADD_INL_A_LO 0u
#define VBS_ALCHEMIST_VECADD_INL_A_HI 1u
#define VBS_ALCHEMIST_VECADD_INL_B_LO 2u
#define VBS_ALCHEMIST_VECADD_INL_B_HI 3u
#define VBS_ALCHEMIST_VECADD_INL_C_LO 4u
#define VBS_ALCHEMIST_VECADD_INL_C_HI 5u
#define VBS_ALCHEMIST_VECADD_INL_SPARE0 6u
#define VBS_ALCHEMIST_VECADD_INL_SPARE1 7u

 


typedef struct {
    uint64_t a;        
    uint64_t b;        
    uint64_t c;        
    uint32_t spare0;   
    uint32_t spare1;   
} vbs_alchemist_vecadd_params_t;
#define VBS_ALCHEMIST_VECADD_PARAM_SIZE 32u   

 


int vbs_alchemist_vecadd_insts(vbs_alchemist_inst_t out[VBS_ALCHEMIST_VECADD_NUM_INSTS]);

 


int vbs_alchemist_vecadd_build(uint8_t out[VBS_ALCHEMIST_VECADD_CODE_SIZE]);

 


void vbs_alchemist_vecadd_list(FILE *out);

 

 






#define VBS_ALCHEMIST_VECADD_WALKER_DW4 0x66020000u

 







uint32_t vbs_alchemist_vecadd_walker_dw6(uint32_t threads_per_group);

 












int vbs_alchemist_vecadd_idd(uint32_t idd[8], uint64_t kernel_start_offset,
                             uint32_t threads_per_group);

#endif  
