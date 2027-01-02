 

















































#ifndef VBS_ALCHEMIST_EU_OPCODES_H
#define VBS_ALCHEMIST_EU_OPCODES_H

#include <stdint.h>

 
 
 

typedef struct {
    const char *name;    
    uint8_t     code;    
    uint8_t     sourced; 

    const char *note;    

} vbs_alchemist_opcode_t;

 
typedef enum {
    VBS_ALCHEMIST_OP_ADD = 0,
    VBS_ALCHEMIST_OP_MUL,
    VBS_ALCHEMIST_OP_MOV,
    VBS_ALCHEMIST_OP_MOV_ALT,    
    VBS_ALCHEMIST_OP_SHL,
    VBS_ALCHEMIST_OP_SEND,
    VBS_ALCHEMIST_OP_SENDC,
    VBS_ALCHEMIST_OP_NOP,
    VBS_ALCHEMIST_OP_AND,
    VBS_ALCHEMIST_OP_OR,
    VBS_ALCHEMIST_OP_XOR,
    VBS_ALCHEMIST_OP_CMP,
    VBS_ALCHEMIST_OP_COUNT
} vbs_alchemist_op_t;

 
 
 
 
 
 
 
 

static const vbs_alchemist_opcode_t VBS_ALCHEMIST_OPCODE_TABLE[] = {
    { "add",    0x40, 1, "[S] Parallel Arithmetic, 2 src. Vol 9, pp.470-476 (Instruction Set Summary) and pp.473-476; binary format Vol 2a, pp.219-224 ('Addition'). Digest §6.3, §6.4." },
    { "mul",    0x41, 1, "[S] Parallel Arithmetic, 2 src. Vol 9, pp.470-476. Digest §6.3." },
    { "mov",    0x61, 1, "[S] Move and Logic, 1 src. Vol 9, p.470 (Move and Logic table); binary format Vol 2a, pp.1111-1115 ('Move'). Digest §6.3, §6.4." },
    { "mov?",   0x01, 0, "[U] UNSOURCED: the Instruction Set Summary table also lists 'mov' at 0x01, but the extracted PRM text never explains what the 0x01 encoding is for (digest §6.3, §9 item 2). The value 0x01 is recorded here only so the entry is visible; the assembler MUST refuse to emit it. DERIVE: find the 0x01 entry in the Vol 9 summary table context (pp.470-476) and the Vol 2a 'Move' pages; if no use is documented, drop this entry. Use 0x61 for all moves." },
    { "shl",    0x69, 1, "[S] Move and Logic, 2 src. Vol 9, pp.470-476; binary format Vol 2a, pp.1275-1279 ('Shift Left'), same 128-bit layout as 'add' (verified against the shl page itself). Digest §6.3, §6.4." },
    { "send",   0x31, 1, "[S] Miscellaneous, 2 src. Vol 9, pp.470-476; binary format Vol 2a, pp.1253-1260 ('Send Message'). Digest §6.3, §6.5." },
    { "sendc",  0x32, 1, "[S] Miscellaneous, 2 src (conditional send). Vol 9, pp.470-476. Digest §6.3." },
    { "nop",    0x60, 1, "[S] Move and Logic, 0 src. Vol 9, pp.470-476. Digest §6.3." },
    { "and",    0x65, 1, "[S] Move and Logic. Vol 9, pp.470-476. Digest §6.3." },
    { "or",     0x66, 1, "[S] Move and Logic. Vol 9, pp.470-476. Digest §6.3." },
    { "xor",    0x67, 1, "[S] Move and Logic. Vol 9, pp.470-476. Digest §6.3." },
    { "cmp",    0x70, 1, "[S] Move and Logic, 2 src. Vol 9, pp.470-476. Digest §6.3." },
};

 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
#define VBS_ALCHEMIST_ACCESS_MODE_NOTE \
    "Access Mode bit location UNSOURCED (digest §6.1, §9 item 1); " \
    "header bits [15:7] = 0, Align1 regioning only; see header note"

 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
#define VBS_ALCHEMIST_ADD_UQ_NOTE \
    "add :uq derived (digest §6.9; Vol 9 p.387 execution types); " \
    "confirm on hardware; fallback is addc (Vol 2a p.230)"

 
 
 
 
 
 
 
 
 
 
 
#define VBS_ALCHEMIST_EXECSIZE_1  0u    
#define VBS_ALCHEMIST_EXECSIZE_2  1u    
#define VBS_ALCHEMIST_EXECSIZE_4  2u    
#define VBS_ALCHEMIST_EXECSIZE_8  3u    
#define VBS_ALCHEMIST_EXECSIZE_16 4u    
#define VBS_ALCHEMIST_EXECSIZE_32 5u    

 
 
 
#define VBS_ALCHEMIST_TYPE_UB 0u
#define VBS_ALCHEMIST_TYPE_UW 1u
#define VBS_ALCHEMIST_TYPE_UD 2u
#define VBS_ALCHEMIST_TYPE_UQ 3u
#define VBS_ALCHEMIST_TYPE_B  4u
#define VBS_ALCHEMIST_TYPE_W  5u
#define VBS_ALCHEMIST_TYPE_D  6u
#define VBS_ALCHEMIST_TYPE_Q  7u
#define VBS_ALCHEMIST_TYPE_HF 9u
#define VBS_ALCHEMIST_TYPE_F  10u
#define VBS_ALCHEMIST_TYPE_DF 11u
#define VBS_ALCHEMIST_TYPE_BF 13u

 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
#define VBS_ALCHEMIST_REGION_F32_V  4u
#define VBS_ALCHEMIST_REGION_F32_W  3u
#define VBS_ALCHEMIST_REGION_F32_H  1u
 
#define VBS_ALCHEMIST_REGION_UQ8_V  3u
#define VBS_ALCHEMIST_REGION_UQ8_W  2u
#define VBS_ALCHEMIST_REGION_UQ8_H  1u
 
#define VBS_ALCHEMIST_REGION_UW16_V 5u
#define VBS_ALCHEMIST_REGION_UW16_W 4u
#define VBS_ALCHEMIST_REGION_UW16_H 1u
 
#define VBS_ALCHEMIST_REGION_SCALAR_V 0u
#define VBS_ALCHEMIST_REGION_SCALAR_W 0u
#define VBS_ALCHEMIST_REGION_SCALAR_H 0u

 
 
 
#define VBS_ALCHEMIST_SFID_NULL   0u
#define VBS_ALCHEMIST_SFID_UGML   1u
#define VBS_ALCHEMIST_SFID_SAMPLER 2u
#define VBS_ALCHEMIST_SFID_GATEWAY 3u    
#define VBS_ALCHEMIST_SFID_DP_DC2 4u
#define VBS_ALCHEMIST_SFID_DP_RC  5u
#define VBS_ALCHEMIST_SFID_URB    6u
#define VBS_ALCHEMIST_SFID_BTD    7u
#define VBS_ALCHEMIST_SFID_RTA    8u
#define VBS_ALCHEMIST_SFID_DP_DCRO 9u
#define VBS_ALCHEMIST_SFID_DP_DC0 10u
#define VBS_ALCHEMIST_SFID_PI     11u
#define VBS_ALCHEMIST_SFID_DP_DC1 12u   
#define VBS_ALCHEMIST_SFID_TGM    13u
#define VBS_ALCHEMIST_SFID_SLM    14u
#define VBS_ALCHEMIST_SFID_UGM    15u

 
 
 
 
 
 
 
#define VBS_ALCHEMIST_MSG_A64_READ  0x11u   
 
#define VBS_ALCHEMIST_MSG_A64_WRITE 0x19u   
 
#define VBS_ALCHEMIST_SIMD_MODE_8   1u
#define VBS_ALCHEMIST_SIMD_MODE_16  2u
 

#define VBS_ALCHEMIST_CMASK_R       0xEu
 
#define VBS_ALCHEMIST_BTI_STATELESS 0xFFu
 

 

#define VBS_ALCHEMIST_DESC_A64_READ_SIMD16  0x08246EFFu
#define VBS_ALCHEMIST_DESC_A64_WRITE_SIMD16 0x08066EFFu
#define VBS_ALCHEMIST_DESC_EOT              0x02000000u
 
#define VBS_ALCHEMIST_EXDESC_A64_WRITE_SIMD16 0x80u

#endif  
