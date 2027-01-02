 



























#ifndef VBS_TURING_VECADD_H
#define VBS_TURING_VECADD_H

#include <stddef.h>
#include <stdint.h>

#include "vbs_turing_sass.h"

 
#define VBS_TURING_VECADD_NUM_INSTS 18u
#define VBS_TURING_VECADD_NUM_REGS  14u
#define VBS_TURING_VECADD_CODE_SIZE \
    (VBS_TURING_VECADD_NUM_INSTS * 16u)   

 
#define VBS_TURING_VECADD_CB_A_OFF    0x00u   
#define VBS_TURING_VECADD_CB_B_OFF    0x08u   
#define VBS_TURING_VECADD_CB_C_OFF    0x10u   
#define VBS_TURING_VECADD_CB_N_OFF    0x18u   
#define VBS_TURING_VECADD_CB_NTID_OFF 0x1cu   
 


#define VBS_TURING_VECADD_PARAM_SIZE 32u
#define VBS_TURING_VECADD_CB_SIZE    256u

 

typedef struct {
    uint64_t a;      
    uint64_t b;      
    uint64_t c;      
    uint32_t n;      
    uint32_t ntid;   
} vbs_turing_vecadd_params_t;

 
#define VBS_TURING_VECADD_R_A_LO     0u    
#define VBS_TURING_VECADD_R_B_LO     2u    
#define VBS_TURING_VECADD_R_C_LO     4u    
#define VBS_TURING_VECADD_R_TID      6u    
#define VBS_TURING_VECADD_R_CTAID    7u    
#define VBS_TURING_VECADD_R_NTID     8u    
#define VBS_TURING_VECADD_R_IDX      9u    
#define VBS_TURING_VECADD_R_N        10u   
#define VBS_TURING_VECADD_R_AVAL     11u   
#define VBS_TURING_VECADD_R_BVAL     12u   
#define VBS_TURING_VECADD_R_SUM      13u   

 


size_t vbs_turing_vecadd_build(vbs_turing_inst_t *out,
                               size_t capacity);

 

void vbs_turing_vecadd_serialize(uint8_t out[VBS_TURING_VECADD_CODE_SIZE]);

#endif  
