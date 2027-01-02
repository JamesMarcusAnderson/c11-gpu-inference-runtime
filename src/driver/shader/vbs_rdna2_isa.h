 




































#ifndef VBS_RDNA2_ISA_H
#define VBS_RDNA2_ISA_H

#include <stddef.h>
#include <stdint.h>

 
typedef enum {
    VBS_RDNA2_FMT_SOPP = 0,   
    VBS_RDNA2_FMT_SMEM,       
    VBS_RDNA2_FMT_VOP1,       
    VBS_RDNA2_FMT_VOP2,       
    VBS_RDNA2_FMT_VOP3A,      
    VBS_RDNA2_FMT_VOP3B,      
    VBS_RDNA2_FMT_FLAT        
} vbs_rdna2_fmt_t;

 
#define VBS_RDNA2_ENC_SOPP 0x17Fu
#define VBS_RDNA2_ENC_SMEM 0x3Du
#define VBS_RDNA2_ENC_VOP1 0x3Fu
#define VBS_RDNA2_ENC_VOP2 0x0u    
#define VBS_RDNA2_ENC_VOP3 0x35u   
#define VBS_RDNA2_ENC_FLAT 0x37u

 




#define VBS_RDNA2_SRC_SGPR(n) ((unsigned)(n))             
#define VBS_RDNA2_SRC_VGPR(n) (256u + (unsigned)(n))      
#define VBS_RDNA2_SRC_VCC_LO  106u
#define VBS_RDNA2_SRC_VCC_HI  107u
#define VBS_RDNA2_SRC_M0      124u
#define VBS_RDNA2_SRC_NULL    125u
#define VBS_RDNA2_SRC_EXEC_LO 126u
#define VBS_RDNA2_SRC_EXEC_HI 127u
#define VBS_RDNA2_SRC_CONST0  128u
#define VBS_RDNA2_SRC_INT(n)  (128u + (unsigned)(n))      
#define VBS_RDNA2_SRC_NEGINT(n) (192u + (unsigned)(n))    
#define VBS_RDNA2_SRC_LITERAL 255u

 

#define VBS_RDNA2_SADDR_NULL 0x7Fu

 

#define VBS_RDNA2_SEG_FLAT    0u
#define VBS_RDNA2_SEG_SCRATCH 1u
#define VBS_RDNA2_SEG_GLOBAL  2u

 
 


typedef enum {
     
    VBS_RDNA2_OP_S_ENDPGM = 0,
    VBS_RDNA2_OP_S_BARRIER,
    VBS_RDNA2_OP_S_WAITCNT,
     
    VBS_RDNA2_OP_S_LOAD_DWORD,
    VBS_RDNA2_OP_S_LOAD_DWORDX2,
    VBS_RDNA2_OP_S_LOAD_DWORDX4,
    VBS_RDNA2_OP_S_LOAD_DWORDX8,
    VBS_RDNA2_OP_S_LOAD_DWORDX16,
     
    VBS_RDNA2_OP_V_MOV_B32,
     
    VBS_RDNA2_OP_V_ADD_F32,
    VBS_RDNA2_OP_V_MUL_F32,
    VBS_RDNA2_OP_V_ADD_NC_U32,
    VBS_RDNA2_OP_V_ADD_CO_CI_U32,
     
    VBS_RDNA2_OP_V_MAD_I32_I24,
    VBS_RDNA2_OP_V_BFE_U32,
    VBS_RDNA2_OP_V_BFI_B32,
     
    VBS_RDNA2_OP_V_MOV_B32_VOP3,
    VBS_RDNA2_OP_V_ADD_F32_VOP3,
    VBS_RDNA2_OP_V_MUL_F32_VOP3,
    VBS_RDNA2_OP_V_ADD_NC_U32_VOP3,
     
    VBS_RDNA2_OP_V_ADD_CO_U32,
     
    VBS_RDNA2_OP_GLOBAL_LOAD_DWORD,
    VBS_RDNA2_OP_GLOBAL_LOAD_DWORDX2,
    VBS_RDNA2_OP_GLOBAL_LOAD_DWORD_ADDTID,
    VBS_RDNA2_OP_GLOBAL_STORE_DWORD,
    VBS_RDNA2_OP_GLOBAL_STORE_DWORDX2,
    VBS_RDNA2_OP_GLOBAL_STORE_DWORDX4,
    VBS_RDNA2_OP_GLOBAL_STORE_DWORD_ADDTID,
    VBS_RDNA2_OP_COUNT
} vbs_rdna2_op_t;

 





typedef struct {
    vbs_rdna2_op_t kind;
    const char *name;        
    vbs_rdna2_fmt_t fmt;
    uint16_t opcode;         
    int sourced;             
    const char *citation;    
} vbs_rdna2_op_entry_t;

 




static const vbs_rdna2_op_entry_t VBS_RDNA2_OP_TABLE[] = {
     
    { VBS_RDNA2_OP_S_ENDPGM, "S_ENDPGM", VBS_RDNA2_FMT_SOPP, 1,
      1, "digest §5.2 SOPP; [RDNA2-ISA] §13.1.5; ISA-XML ENC_SOPP op 1" },
    { VBS_RDNA2_OP_S_BARRIER, "S_BARRIER", VBS_RDNA2_FMT_SOPP, 10,
      1, "digest §5.2 SOPP; [RDNA2-ISA] §13.1.5; ISA-XML ENC_SOPP op 10" },
    { VBS_RDNA2_OP_S_WAITCNT, "S_WAITCNT", VBS_RDNA2_FMT_SOPP, 12,
      1, "digest §5.2 SOPP; [RDNA2-ISA] §13.1.5; ISA-XML ENC_SOPP op 12" },
     
    { VBS_RDNA2_OP_S_LOAD_DWORD, "S_LOAD_DWORD", VBS_RDNA2_FMT_SMEM, 0,
      1, "digest §5.2 SMEM; [RDNA2-ISA] §13.2.1; ISA-XML ENC_SMEM op 0" },
    { VBS_RDNA2_OP_S_LOAD_DWORDX2, "S_LOAD_DWORDX2", VBS_RDNA2_FMT_SMEM, 1,
      1, "digest §5.2 SMEM; [RDNA2-ISA] §13.2.1; ISA-XML ENC_SMEM op 1" },
    { VBS_RDNA2_OP_S_LOAD_DWORDX4, "S_LOAD_DWORDX4", VBS_RDNA2_FMT_SMEM, 2,
      1, "digest §5.2 SMEM; [RDNA2-ISA] §13.2.1" },
    { VBS_RDNA2_OP_S_LOAD_DWORDX8, "S_LOAD_DWORDX8", VBS_RDNA2_FMT_SMEM, 3,
      1, "digest §5.2 SMEM; [RDNA2-ISA] §13.2.1" },
    { VBS_RDNA2_OP_S_LOAD_DWORDX16, "S_LOAD_DWORDX16", VBS_RDNA2_FMT_SMEM, 4,
      1, "digest §5.2 SMEM; [RDNA2-ISA] §13.2.1" },
     
    { VBS_RDNA2_OP_V_MOV_B32, "V_MOV_B32", VBS_RDNA2_FMT_VOP1, 1,
      1, "digest §5.2 VOP1; [RDNA2-ISA] §13.3.2; ISA-XML ENC_VOP1 op 1" },
     
    { VBS_RDNA2_OP_V_ADD_F32, "V_ADD_F32", VBS_RDNA2_FMT_VOP2, 3,
      1, "[RDNA2-ISA] §13.3.1 VOP2 table; ISA-XML ENC_VOP2 op 3" },
    { VBS_RDNA2_OP_V_MUL_F32, "V_MUL_F32", VBS_RDNA2_FMT_VOP2, 8,
      1, "[RDNA2-ISA] §13.3.1 VOP2 table; ISA-XML ENC_VOP2 op 8" },
    { VBS_RDNA2_OP_V_ADD_NC_U32, "V_ADD_NC_U32", VBS_RDNA2_FMT_VOP2, 37,
      1, "digest §5.2 VOP2; [RDNA2-ISA] §13.3.1; ISA-XML ENC_VOP2 op 37" },
    { VBS_RDNA2_OP_V_ADD_CO_CI_U32, "V_ADD_CO_CI_U32", VBS_RDNA2_FMT_VOP2, 40,
      1, "digest §5.2 VOP2; [RDNA2-ISA] §13.3.1; ISA-XML ENC_VOP2 op 40" },
     
    { VBS_RDNA2_OP_V_MAD_I32_I24, "V_MAD_I32_I24", VBS_RDNA2_FMT_VOP3A, 322,
      1, "[RDNA2-ISA] §13.3.4 Table 83; ISA-XML ENC_VOP3 op 322" },
    { VBS_RDNA2_OP_V_BFE_U32, "V_BFE_U32", VBS_RDNA2_FMT_VOP3A, 328,
      1, "[RDNA2-ISA] §13.3.4 Table 83; ISA-XML ENC_VOP3 op 328" },
    { VBS_RDNA2_OP_V_BFI_B32, "V_BFI_B32", VBS_RDNA2_FMT_VOP3A, 330,
      1, "[RDNA2-ISA] §13.3.4 Table 83; ISA-XML ENC_VOP3 op 330" },
     
    { VBS_RDNA2_OP_V_MOV_B32_VOP3, "V_MOV_B32 (VOP3A)", VBS_RDNA2_FMT_VOP3A, 385,
      1, "ISA-XML ENC_VOP3 op 385 for V_MOV_B32 (VOP1 op 1 + 384)" },
    { VBS_RDNA2_OP_V_ADD_F32_VOP3, "V_ADD_F32 (VOP3A)", VBS_RDNA2_FMT_VOP3A, 259,
      1, "ISA-XML ENC_VOP3 op 259 for V_ADD_F32 (VOP2 op 3 + 256)" },
    { VBS_RDNA2_OP_V_MUL_F32_VOP3, "V_MUL_F32 (VOP3A)", VBS_RDNA2_FMT_VOP3A, 264,
      1, "ISA-XML ENC_VOP3 op 264 for V_MUL_F32 (VOP2 op 8 + 256)" },
    { VBS_RDNA2_OP_V_ADD_NC_U32_VOP3, "V_ADD_NC_U32 (VOP3A)", VBS_RDNA2_FMT_VOP3A, 293,
      1, "ISA-XML ENC_VOP3 op 293 for V_ADD_NC_U32 (VOP2 op 37 + 256)" },
     
    { VBS_RDNA2_OP_V_ADD_CO_U32, "V_ADD_CO_U32", VBS_RDNA2_FMT_VOP3B, 783,
      1, "digest §5.2 VOP3B; [RDNA2-ISA] §13.3.5; ISA-XML VOP3_SDST_ENC op 783" },
     
    { VBS_RDNA2_OP_GLOBAL_LOAD_DWORD, "GLOBAL_LOAD_DWORD", VBS_RDNA2_FMT_FLAT, 12,
      1, "digest §5.2 FLAT; [RDNA2-ISA] §13.8 Table 103; ISA-XML ENC_FLAT_GLBL op 12" },
    { VBS_RDNA2_OP_GLOBAL_LOAD_DWORDX2, "GLOBAL_LOAD_DWORDX2", VBS_RDNA2_FMT_FLAT, 13,
      1, "digest §5.2 FLAT; [RDNA2-ISA] §13.8 Table 103" },
    { VBS_RDNA2_OP_GLOBAL_LOAD_DWORD_ADDTID, "GLOBAL_LOAD_DWORD_ADDTID", VBS_RDNA2_FMT_FLAT, 22,
      1, "digest §5.2 FLAT; [RDNA2-ISA] §12.8 + §13.8 Table 103; ISA-XML ENC_FLAT_GLBL op 22" },
    { VBS_RDNA2_OP_GLOBAL_STORE_DWORD, "GLOBAL_STORE_DWORD", VBS_RDNA2_FMT_FLAT, 28,
      1, "digest §5.2 FLAT; [RDNA2-ISA] §13.8 Table 103; ISA-XML ENC_FLAT_GLBL op 28" },
    { VBS_RDNA2_OP_GLOBAL_STORE_DWORDX2, "GLOBAL_STORE_DWORDX2", VBS_RDNA2_FMT_FLAT, 29,
      1, "digest §5.2 FLAT; [RDNA2-ISA] §13.8 Table 103" },
    { VBS_RDNA2_OP_GLOBAL_STORE_DWORDX4, "GLOBAL_STORE_DWORDX4", VBS_RDNA2_FMT_FLAT, 30,
      1, "digest §5.2 FLAT; [RDNA2-ISA] §13.8 Table 103" },
    { VBS_RDNA2_OP_GLOBAL_STORE_DWORD_ADDTID, "GLOBAL_STORE_DWORD_ADDTID", VBS_RDNA2_FMT_FLAT, 23,
      1, "digest §5.2 FLAT; [RDNA2-ISA] §12.8 + §13.8 Table 103; ISA-XML ENC_FLAT_GLBL op 23" },
};

 
#define VBS_RDNA2_OP_TABLE_COUNT \
    (sizeof(VBS_RDNA2_OP_TABLE) / sizeof(VBS_RDNA2_OP_TABLE[0]))

 

static inline const vbs_rdna2_op_entry_t *vbs_rdna2_op_lookup(
        vbs_rdna2_op_t kind) {
    if ((int)kind < 0 || (unsigned)kind >= VBS_RDNA2_OP_TABLE_COUNT)
        return NULL;
     
    if (VBS_RDNA2_OP_TABLE[kind].kind != kind)
        return NULL;
    return &VBS_RDNA2_OP_TABLE[kind];
}

 

static inline uint16_t vbs_rdna2_opcode(vbs_rdna2_op_t kind, int *ok) {
    const vbs_rdna2_op_entry_t *e = vbs_rdna2_op_lookup(kind);
    if (!e || !e->sourced) {
        if (ok)
            *ok = 0;
        return 0;
    }
    if (ok)
        *ok = 1;
    return e->opcode;
}

#endif  
