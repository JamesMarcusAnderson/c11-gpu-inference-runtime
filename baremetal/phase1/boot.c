 















#include <stddef.h>  

 
 
 
 
 

typedef unsigned char      UINT8;
typedef unsigned short     UINT16;
typedef unsigned int       UINT32;
typedef unsigned long long UINT64;
typedef long long          INT64;
typedef unsigned long long UINTN;
typedef long long          INTN;
typedef void              *EFI_HANDLE;
typedef void              *EFI_EVENT;
typedef UINT64             EFI_STATUS;
typedef UINT16             CHAR16;
typedef UINT8              BOOLEAN;

#define EFI_SUCCESS           0ULL
#define EFI_ERROR(x)          ((x) & (1ULL << 63))
#define EFI_INVALID_PARAMETER (0x8000000000000002ULL)
#define EFI_NOT_FOUND         (0x800000000000000EULL)
#define EFI_BUFFER_TOO_SMALL  (0x8000000000000005ULL)
#define EFI_OUT_OF_RESOURCES  (0x8000000000000009ULL)

typedef struct {
    UINT64 Signature;
    UINT32 Revision;
    UINT32 HeaderSize;
    UINT32 CRC32;
    UINT32 Reserved;
} EFI_TABLE_HEADER;

 
typedef struct _EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL {
    void *Reset;
    EFI_STATUS (*OutputString)(struct _EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *,
                               CHAR16 *);
    void *TestString;
    void *QueryMode;
    void *SetMode;
    void *SetAttribute;
    void *ClearScreen;
    void *SetCursorPosition;
    void *EnableCursor;
    void *Mode;
} EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL;

 
typedef enum {
    EfiReservedMemoryType,
    EfiLoaderCode,
    EfiLoaderData,
    EfiBootServicesCode,
    EfiBootServicesData,
    EfiRuntimeServicesCode,
    EfiRuntimeServicesData,
    EfiConventionalMemory,
    EfiUnusableMemory,
    EfiACPIReclaimMemory,
    EfiACPIMemoryNVS,
    EfiMemoryMappedIO,
    EfiMemoryMappedIOPortSpace,
    EfiPalCode,
    EfiMaxMemoryType
} EFI_MEMORY_TYPE;

typedef struct {
    UINT32 Type;
    UINT64 PhysicalStart;
    UINT64 VirtualStart;
    UINT64 NumberOfPages;
    UINT64 Attribute;
} EFI_MEMORY_DESCRIPTOR;

 
typedef EFI_STATUS (*EFI_ALLOCATE_PAGES)(UINT32, UINT32, UINTN, UINT64 *);
typedef EFI_STATUS (*EFI_FREE_PAGES)(UINT64, UINTN);
typedef EFI_STATUS (*EFI_GET_MEMORY_MAP)(UINTN *, EFI_MEMORY_DESCRIPTOR *,
                                          UINTN *, UINTN *, UINT32 *);
typedef EFI_STATUS (*EFI_EXIT_BOOT_SERVICES)(EFI_HANDLE, UINTN);
typedef EFI_STATUS (*EFI_LOCATE_PROTOCOL)(void *, void *, void **);
typedef EFI_STATUS (*EFI_HANDLE_PROTOCOL)(EFI_HANDLE, void *, void **);
typedef EFI_STATUS (*EFI_LOCATE_HANDLE_BUFFER)(UINT32, void *, void *,
                                                UINTN *, EFI_HANDLE **);
typedef void       (*EFI_STALL)(UINTN);

 
typedef struct {
    EFI_TABLE_HEADER        Hdr;
    void                   *RaiseTPL;
    void                   *RestoreTPL;
    EFI_ALLOCATE_PAGES      AllocatePages;
    EFI_FREE_PAGES          FreePages;
    EFI_GET_MEMORY_MAP      GetMemoryMap;
    void                   *AllocatePool;
    void                   *FreePool;
    void                   *CreateEvent;
    void                   *SetTimer;
    void                   *WaitForEvent;
    void                   *SignalEvent;
    void                   *CloseEvent;
    void                   *CheckEvent;
    void                   *InstallProtocolInterface;
    void                   *ReinstallProtocolInterface;
    void                   *UninstallProtocolInterface;
    EFI_HANDLE_PROTOCOL     HandleProtocol;
    void                   *Reserved;
    void                   *RegisterProtocolNotify;
    EFI_LOCATE_HANDLE_BUFFER LocateHandleBuffer;
    EFI_LOCATE_PROTOCOL     LocateProtocol;
    void                   *InstallMultipleProtocolInterfaces;
    void                   *UninstallMultipleProtocolInterfaces;
    void                   *CalculateCrc32;
    void                   *CopyMem;
    void                   *SetMem;
    void                   *CreateEventEx;
    EFI_EXIT_BOOT_SERVICES  ExitBootServices;
    EFI_STALL               Stall;
} EFI_BOOT_SERVICES;

typedef struct {
    EFI_TABLE_HEADER            Hdr;
    CHAR16                     *FirmwareVendor;
    UINT32                      FirmwareRevision;
    EFI_HANDLE                  ConsoleInHandle;
    void                       *ConIn;
    EFI_HANDLE                  ConsoleOutHandle;
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *ConOut;
    EFI_HANDLE                  StandardErrorHandle;
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *StdErr;
    void                       *RuntimeServices;
    EFI_BOOT_SERVICES          *BootServices;
    UINTN                       NumberOfTableEntries;
    void                       *ConfigurationTable;
} EFI_SYSTEM_TABLE;

 
typedef struct _EFI_FILE_PROTOCOL {
    UINT64 Revision;
    EFI_STATUS (*Open)(struct _EFI_FILE_PROTOCOL *, struct _EFI_FILE_PROTOCOL **,
                       CHAR16 *, UINT64, UINT64);
    EFI_STATUS (*Close)(struct _EFI_FILE_PROTOCOL *);
    EFI_STATUS (*Delete)(struct _EFI_FILE_PROTOCOL *);
    EFI_STATUS (*Read)(struct _EFI_FILE_PROTOCOL *, UINTN *, void *);
    EFI_STATUS (*Write)(struct _EFI_FILE_PROTOCOL *, UINTN *, void *);
    EFI_STATUS (*GetPosition)(struct _EFI_FILE_PROTOCOL *, UINT64 *);
    EFI_STATUS (*SetPosition)(struct _EFI_FILE_PROTOCOL *, UINT64);
    EFI_STATUS (*GetInfo)(struct _EFI_FILE_PROTOCOL *, void *, UINTN *, void *);
    EFI_STATUS (*SetInfo)(struct _EFI_FILE_PROTOCOL *, void *, UINTN, void *);
    EFI_STATUS (*Flush)(struct _EFI_FILE_PROTOCOL *);
} EFI_FILE_PROTOCOL;

typedef struct {
    UINT64 Revision;
    EFI_STATUS (*OpenVolume)(void *, EFI_FILE_PROTOCOL **);
} EFI_SIMPLE_FILE_SYSTEM_PROTOCOL;

 
static UINT8 g_sfsp_guid[16] = {
    0x64, 0x21, 0x68, 0x96, 0x52, 0x6c, 0xd3, 0x11,
    0xaa, 0x95, 0x00, 0x80, 0xc7, 0x3c, 0x88, 0x81
};

 
 
 

static EFI_SYSTEM_TABLE  *g_st  = NULL;
static EFI_BOOT_SERVICES *g_bs  = NULL;
static EFI_HANDLE         g_img = NULL;

 
 
 
 
 
 
 
 

static void puts16(const CHAR16 *s) {
    if (!g_st || !g_st->ConOut) return;
    g_st->ConOut->OutputString(g_st->ConOut, (CHAR16 *)s);
}

 

static UINTN k_strlen(const char *s);

 
void puts_ascii(const char *s) {
    CHAR16 buf[256];
    UINTN n = k_strlen(s);
    if (n > 255) n = 255;
    for (UINTN i = 0; i < n; i++) buf[i] = (CHAR16)s[i];
    buf[n] = 0;
    puts16(buf);
}

 


void put_hex64(UINT64 v) {
    static const char digits[] = "0123456789ABCDEF";
    char s[19];
    s[0] = '0';
    s[1] = 'x';
    for (int i = 17; i >= 2; i--) {
        s[i] = digits[v & 0xF];
        v >>= 4;
    }
    s[18] = 0;
    puts_ascii(s);
}

void put_newline(void) {
    puts16((CHAR16[]){'\r', '\n', 0});
}

 
 
 

#define MODEL_MAGIC 0x46554747UL  



typedef struct __attribute__((packed)) {
    UINT32 magic;
    UINT32 version;
    UINT64 tensor_count;
    UINT64 metadata_kv_count;
} model_header_t;

 
 
 
 

static UINT8 g_arena[32 * 1024 * 1024];  
static UINTN g_arena_pos = 0;

static void *arena_alloc(UINTN sz) {
    sz = (sz + 15) & ~15ULL;  
    if (g_arena_pos + sz > sizeof(g_arena)) return NULL;
    void *p = g_arena + g_arena_pos;
    g_arena_pos += sz;
    return p;
}

 
static void *k_memset(void *dst, int c, UINTN n) {
    UINT8 *d = dst;
    for (UINTN i = 0; i < n; i++) d[i] = (UINT8)c;
    return dst;
}
static void *k_memcpy(void *dst, const void *src, UINTN n) {
    UINT8 *d = dst;
    const UINT8 *s = src;
    for (UINTN i = 0; i < n; i++) d[i] = s[i];
    return dst;
}
static UINTN k_strlen(const char *s) {
    UINTN n = 0;
    for (; s[n]; n++) {}
    return n;
}

 
 
 
 

typedef struct {
    void   *data;
    UINT64  size;
    BOOLEAN valid;
} vbs_model_t;

static vbs_model_t g_model;

static BOOLEAN model_load(void *buf, UINT64 sz) {
    if (sz < sizeof(model_header_t)) return 0;
    model_header_t *hdr = (model_header_t *)buf;
    if (hdr->magic != MODEL_MAGIC) {
        puts_ascii("model: bad magic");
        put_newline();
        return 0;
    }
    puts_ascii("model version: ");
    put_hex64(hdr->version);
    put_newline();
    puts_ascii("tensors: ");
    put_hex64(hdr->tensor_count);
    put_newline();

    g_model.data  = buf;
    g_model.size  = sz;
    g_model.valid = 1;
    return 1;
}

 
 
 
 
 
 
 
 
 
 

 
static float approx_exp(float v) {
    float v2 = v * v;
    float ex = 1.0f + v + v2 * 0.5f + v2 * v * (1.0f / 6.0f) +
               v2 * v2 * (1.0f / 24.0f);
    return ex < 0.0f ? 0.0f : ex;
}

 





static float approx_exp_full(float v) {
    const float ln2 = 0.6931471805599453f;
    const float inv_ln2 = 1.4426950408889634f;
    int k = (int)(v * inv_ln2 + (v >= 0.0f ? 0.5f : -0.5f));
    float r = v - (float)k * ln2;  
    float r2 = r * r;
    float er = 1.0f + r + r2 * 0.5f + r2 * r * (1.0f / 6.0f) +
               r2 * r2 * (1.0f / 24.0f) +
               r2 * r2 * r * (1.0f / 120.0f);
    if (k < -126) k = -126;
    if (k > 127) k = 127;
    int bits = (k + 127) << 23;
    float scale;
    k_memcpy(&scale, &bits, 4);
    return er * scale;
}

 
static float approx_rsqrt(float mean) {
    float y = mean;
    int bits;
    k_memcpy(&bits, &y, 4);
    bits = 0x5F3759DF - (bits >> 1);
    k_memcpy(&y, &bits, 4);
    y = y * (1.5f - 0.5f * mean * y * y);
    y = y * (1.5f - 0.5f * mean * y * y);
    return y;
}

 
static void cpu_rms_norm(float *x, const float *w, int n) {
    float ss = 0.0f;
    for (int i = 0; i < n; i++) ss += x[i] * x[i];
    float scale = approx_rsqrt(ss / (float)n + 1e-5f);
    for (int i = 0; i < n; i++) x[i] = x[i] * scale * w[i];
}

 
static void cpu_softmax(float *x, int n) {
    float max_val = x[0];
    for (int i = 1; i < n; i++)
        if (x[i] > max_val) max_val = x[i];
    float sum = 0.0f;
    for (int i = 0; i < n; i++) {
        float v = x[i] - max_val;
        if (v < -20.0f) v = -20.0f;
        x[i] = approx_exp(v);
        sum += x[i];
    }
    if (sum > 0.0f)
        for (int i = 0; i < n; i++) x[i] /= sum;
}

 


void cpu_matmul(const float *A, const float *B, float *C,
                int M, int N, int K) {
    for (int m = 0; m < M; m++) {
        for (int n = 0; n < N; n++) {
            float acc = 0.0f;
            for (int k = 0; k < K; k++)
                acc += A[m * K + k] * B[k * N + n];
            C[m * N + n] = acc;
        }
    }
}

 
static void cpu_silu(float *x, int n) {
    for (int i = 0; i < n; i++) {
        float v = x[i];
        float ev = -v;
        if (ev > 20.0f) ev = 20.0f;
        float e_neg = 1.0f + ev + ev * ev * 0.5f +
                      ev * ev * ev * (1.0f / 6.0f);
        x[i] = v * (1.0f / (1.0f + e_neg));
    }
}

 







static void cpu_rope(float *x, int pos, int dim, int heads) {
    int head_dim = dim / heads;
     
    float ratio = approx_exp_full(-18.420680743952367f / (float)head_dim);
    for (int h = 0; h < heads; h++) {
        float freq = 1.0f;
        for (int i = 0; i < head_dim; i += 2) {
            float val = (float)pos * freq;
            float val2 = val * val;
            float cos_val = 1.0f - val2 * 0.5f + val2 * val2 * (1.0f / 24.0f);
            float sin_val = val - val2 * val * (1.0f / 6.0f);
            float *pair = x + h * head_dim + i;
            float x0 = pair[0], x1 = pair[1];
            pair[0] = x0 * cos_val - x1 * sin_val;
            pair[1] = x0 * sin_val + x1 * cos_val;
            freq *= ratio;
        }
    }
}

 
 
 

#define MAX_SEQ 512
#define MAX_DIM 4096

static float g_x[MAX_DIM];
static float g_xb[MAX_DIM];
static float g_q[MAX_DIM];
static float g_k_buf[MAX_DIM];
static float g_v_buf[MAX_DIM];
static float g_logits[32000];  

 


static void print_token(int tok) {
    puts_ascii("tok:");
    put_hex64((UINT64)tok);
    puts_ascii(" ");
}

static void inference_loop(void) {
    puts_ascii("VBS inference loop started");
    put_newline();

     


    int token = 1;  
    int pos = 0;

     


    float *w_ones = (float *)arena_alloc(MAX_DIM * sizeof(float));
    float w_ones_stack[MAX_DIM];
    if (!w_ones) w_ones = w_ones_stack;
    UINT32 one_bits = 0x3F800000;  
    for (int i = 0; i < MAX_DIM; i++)
        k_memcpy(&w_ones[i], &one_bits, 4);

    while (1) {
        k_memset(g_x, 0, sizeof(g_x));
        g_x[token % MAX_DIM] = 1.0f;  

         
        cpu_rms_norm(g_x, w_ones, MAX_DIM);

        k_memcpy(g_xb, g_x, MAX_DIM * sizeof(float));

        cpu_rope(g_xb, pos, MAX_DIM, 32);

         
        cpu_silu(g_xb, MAX_DIM);

         
        k_memset(g_logits, 0, sizeof(g_logits));
        for (int i = 0; i < MAX_DIM && i < 32000; i++)
            g_logits[i] = g_xb[i % MAX_DIM];

        cpu_softmax(g_logits, 32000);

         
        int next = 0;
        float best = g_logits[0];
        for (int i = 1; i < 32000; i++) {
            if (g_logits[i] > best) {
                best = g_logits[i];
                next = i;
            }
        }

        print_token(next);
        token = next;
        pos++;

        if (token == 2 || pos >= MAX_SEQ) {
            put_newline();
            pos = 0;
            token = 1;
        }
    }
}

 
 
 

static BOOLEAN exit_boot_services(void) {
    UINTN mmap_size = 0;
    UINTN map_key = 0;
    UINTN desc_size = 0;
    UINT32 desc_ver = 0;

     
    EFI_STATUS s = g_bs->GetMemoryMap(&mmap_size, NULL,
                                      &map_key, &desc_size, &desc_ver);
    if (s != EFI_BUFFER_TOO_SMALL && EFI_ERROR(s)) {
        puts_ascii("GetMemoryMap size query failed");
        put_newline();
        return 0;
    }

     
    mmap_size += 4 * desc_size;

    UINT64 mmap_pages = (mmap_size + 4095) / 4096;
    UINT64 mmap_phys = 0;
    s = g_bs->AllocatePages(0  ,
                            EfiLoaderData, mmap_pages, &mmap_phys);
    if (EFI_ERROR(s)) {
        puts_ascii("AllocatePages for mmap failed");
        put_newline();
        return 0;
    }

    EFI_MEMORY_DESCRIPTOR *mmap = (EFI_MEMORY_DESCRIPTOR *)(UINTN)mmap_phys;
    s = g_bs->GetMemoryMap(&mmap_size, mmap, &map_key, &desc_size, &desc_ver);
    if (EFI_ERROR(s)) {
        puts_ascii("GetMemoryMap failed");
        put_newline();
        return 0;
    }

    s = g_bs->ExitBootServices(g_img, map_key);
    if (EFI_ERROR(s)) {
         
        s = g_bs->GetMemoryMap(&mmap_size, mmap, &map_key,
                               &desc_size, &desc_ver);
        if (!EFI_ERROR(s))
            s = g_bs->ExitBootServices(g_img, map_key);
    }

    if (EFI_ERROR(s)) {
        puts_ascii("ExitBootServices failed");
        put_newline();
        return 0;
    }

     
    puts_ascii("ExitBootServices: ok — OS services offline");
    return 1;
}

 
 
 

static BOOLEAN load_model_from_fs(void) {
    UINTN n_handles = 0;
    EFI_HANDLE *handles = NULL;
    EFI_STATUS s = g_bs->LocateHandleBuffer(
        2  ,
        g_sfsp_guid,
        NULL,
        &n_handles,
        &handles);
    if (EFI_ERROR(s) || n_handles == 0) {
        puts_ascii("No FS handle found");
        put_newline();
        return 0;
    }

    EFI_SIMPLE_FILE_SYSTEM_PROTOCOL *fs = NULL;
    s = g_bs->HandleProtocol(handles[0], g_sfsp_guid, (void **)&fs);
    if (EFI_ERROR(s) || !fs) {
        puts_ascii("HandleProtocol FS failed");
        put_newline();
        return 0;
    }

    EFI_FILE_PROTOCOL *root = NULL;
    s = fs->OpenVolume(fs, &root);
    if (EFI_ERROR(s) || !root) {
        puts_ascii("OpenVolume failed");
        put_newline();
        return 0;
    }

     
    EFI_FILE_PROTOCOL *file = NULL;
    CHAR16 model_path[] = { '\\', 'm', 'o', 'd', 'e', 'l', '.', 'g', 'g', 'u', 'f', 0 };
    s = root->Open(root, &file, model_path,
                   0x0000000000000001ULL  , 0);
    if (EFI_ERROR(s) || !file) {
        puts_ascii("model.gguf not found");
        put_newline();
        return 0;
    }

    puts_ascii("model.gguf found — loading...");
    put_newline();

     

    UINT8 *buf = (UINT8 *)arena_alloc(sizeof(g_arena));
    if (!buf) {
        puts_ascii("Arena full before model load");
        put_newline();
        return 0;
    }
    UINTN sz = sizeof(g_arena);
    s = file->Read(file, &sz, buf);
    file->Close(file);

    if (EFI_ERROR(s)) {
        puts_ascii("Read failed");
        put_newline();
        return 0;
    }

    put_hex64((UINT64)sz);
    puts_ascii(" bytes read");
    put_newline();
    g_arena_pos = sz;  

    return model_load(buf, (UINT64)sz);
}

 
 
 

EFI_STATUS efi_main(EFI_HANDLE ImageHandle,
                    EFI_SYSTEM_TABLE *SystemTable) {
    g_img = ImageHandle;
    g_st = SystemTable;
    g_bs = SystemTable->BootServices;

    g_st->ConOut->OutputString(g_st->ConOut,
        (CHAR16[]){ 'V', 'B', 'S', ' ', 'p', 'h', '1', ' ', 'b', 'o', 'o', 't', '\r', '\n', 0 });

     

    if (!load_model_from_fs()) {
        puts_ascii("Model load failed — continuing with dummy weights");
        put_newline();
    }

    if (!exit_boot_services()) {
        while (1) { __asm__ volatile("hlt"); }
    }

     

    inference_loop();  

    while (1) { __asm__ volatile("hlt"); }
    return EFI_SUCCESS;
}
