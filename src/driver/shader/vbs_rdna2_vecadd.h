 




































































#ifndef VBS_RDNA2_VECADD_H
#define VBS_RDNA2_VECADD_H

#include <stddef.h>
#include <stdint.h>

#include "vbs_rdna2_asm.h"

 
#define VBS_RDNA2_VECADD_NUM_INSTS 7u
#define VBS_RDNA2_VECADD_CODE_SIZE 40u   

 
#define VBS_RDNA2_VECADD_S_A_LO 0u   
#define VBS_RDNA2_VECADD_S_B_LO 2u   
#define VBS_RDNA2_VECADD_S_C_LO 4u   
#define VBS_RDNA2_VECADD_S_COUNT 6u  
#define VBS_RDNA2_VECADD_V_A    0u   
#define VBS_RDNA2_VECADD_V_B    1u   
#define VBS_RDNA2_VECADD_V_SUM  2u   
#define VBS_RDNA2_VECADD_V_COUNT 3u  

 
#define VBS_RDNA2_VECADD_THREADS_PER_GROUP 64u
#define VBS_RDNA2_VECADD_NUM_THREAD_X 64u
#define VBS_RDNA2_VECADD_NUM_THREAD_Y 1u
#define VBS_RDNA2_VECADD_NUM_THREAD_Z 1u
#define VBS_RDNA2_VECADD_DISPATCH_INITIATOR 0x1u   

 





#define VBS_RDNA2_VECADD_PGM_RSRC1 0x00000000u
#define VBS_RDNA2_VECADD_PGM_RSRC2 0x0000000Cu   
#define VBS_RDNA2_VECADD_PGM_RSRC3 0x00000000u

 

#define VBS_RDNA2_DESC_SIZE 64u
#define VBS_RDNA2_DESC_GROUP_SEGMENT_FIXED_SIZE 0x00u
#define VBS_RDNA2_DESC_PRIVATE_SEGMENT_FIXED_SIZE 0x04u
#define VBS_RDNA2_DESC_KERNARG_SIZE 0x08u
#define VBS_RDNA2_DESC_CODE_ENTRY_BYTE_OFFSET 0x10u
#define VBS_RDNA2_DESC_PGM_RSRC3 0x2Cu
#define VBS_RDNA2_DESC_PGM_RSRC1 0x30u
#define VBS_RDNA2_DESC_PGM_RSRC2 0x34u
#define VBS_RDNA2_DESC_CODE_PROPERTIES 0x38u
 


#define VBS_RDNA2_VECADD_ENTRY_OFFSET 256u

 




#define VBS_RDNA2_ELF_MACHINE 224u
#define VBS_RDNA2_ELF_OSABI_HSA 64u
#define VBS_RDNA2_ELF_ABIVERSION_V5 3u
#define VBS_RDNA2_ELF_FLAGS_GFX1030 0x036u
#define VBS_RDNA2_ELF_RODATA_OFF 0x100u   
#define VBS_RDNA2_ELF_TEXT_OFF 0x200u     
#define VBS_RDNA2_ELF_TEXT_VADDR 0x200u   

 

#define VBS_RDNA2_ELF_SIZE 0x448u   

 
#define VBS_RDNA2_VECADD_SYM "vbs_rdna2_vecadd"
#define VBS_RDNA2_VECADD_SYM_KD "vbs_rdna2_vecadd.kd"

 

 


static inline uint32_t vbs_rdna2_vgprs_field(unsigned vgprs_used,
                                             int wave64) {
    unsigned gran = wave64 ? 4u : 8u;
    unsigned groups = (vgprs_used + gran - 1u) / gran;
    return groups == 0 ? 0u : groups - 1u;
}

 

static inline uint32_t vbs_rdna2_lds_size_field(uint32_t lds_bytes) {
    return (lds_bytes + 511u) / 512u;
}

 

 


size_t vbs_rdna2_vecadd_build(vbs_rdna2_inst_t *out,
                              size_t capacity);

 


void vbs_rdna2_vecadd_serialize(
        uint8_t out[VBS_RDNA2_VECADD_CODE_SIZE]);

 

 






void vbs_rdna2_vecadd_descriptor(uint8_t out[VBS_RDNA2_DESC_SIZE]);

 

 



size_t vbs_rdna2_vecadd_elf(uint8_t *out, size_t capacity);

 

 



typedef struct {
    uint32_t num_thread_x;   
    uint32_t num_thread_y;   
    uint32_t num_thread_z;   
    uint32_t dim_x;          
    uint32_t dim_y;          
    uint32_t dim_z;          
    uint32_t initiator;      
    uint32_t pgm_rsrc1;      
    uint32_t pgm_rsrc2;      
    uint32_t pgm_rsrc3;      
    uint32_t user_data[6];   

} vbs_rdna2_vecadd_dispatch_t;

 


void vbs_rdna2_vecadd_dispatch(uint64_t a, uint64_t b, uint64_t c,
                               uint32_t n,
                               vbs_rdna2_vecadd_dispatch_t *out);

#endif  
