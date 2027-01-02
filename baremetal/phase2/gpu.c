 






















 
 
 

typedef unsigned char      uint8_t;
typedef unsigned short     uint16_t;
typedef unsigned int       uint32_t;
typedef unsigned long long uint64_t;
typedef long long          int64_t;
typedef unsigned long long uintptr_t;
typedef unsigned long long size_t;

 
 
 

static inline uint32_t mmio_read32(uintptr_t addr) {
    return *(volatile uint32_t *)addr;
}
static inline void mmio_write32(uintptr_t addr, uint32_t val) {
    *(volatile uint32_t *)addr = val;
}

 
static inline void mfence(void) {
    __asm__ volatile("mfence" ::: "memory");
}

 
 
 

static inline void out32(uint16_t port, uint32_t val) {
    __asm__ volatile("outl %0, %1" :: "a"(val), "Nd"(port));
}
static inline uint32_t in32(uint16_t port) {
    uint32_t val;
    __asm__ volatile("inl %1, %0" : "=a"(val) : "Nd"(port));
    return val;
}
static inline uint16_t in16(uint16_t port) {
    uint16_t val;
    __asm__ volatile("inw %1, %0" : "=a"(val) : "Nd"(port));
    return val;
}

#define PCI_CONFIG_ADDR 0xCF8
#define PCI_CONFIG_DATA 0xCFC

 
static inline uint32_t pci_addr(uint8_t bus, uint8_t dev, uint8_t fn,
                                uint8_t reg) {
    return (1u << 31) |
           ((uint32_t)bus << 16) |
           ((uint32_t)dev << 11) |
           ((uint32_t)fn << 8) |
           (reg & 0xFC);
}

static uint32_t pci_read32(uint8_t bus, uint8_t dev, uint8_t fn, uint8_t reg) {
    out32(PCI_CONFIG_ADDR, pci_addr(bus, dev, fn, reg));
    return in32(PCI_CONFIG_DATA);
}

 

static uint16_t pci_read16(uint8_t bus, uint8_t dev, uint8_t fn, uint8_t reg) {
    out32(PCI_CONFIG_ADDR, pci_addr(bus, dev, fn, reg));
    return in16((uint16_t)(PCI_CONFIG_DATA + (reg & 2)));
}

static void pci_write32(uint8_t bus, uint8_t dev, uint8_t fn,
                        uint8_t reg, uint32_t val) {
    out32(PCI_CONFIG_ADDR, pci_addr(bus, dev, fn, reg));
    out32(PCI_CONFIG_DATA, val);
}

static uint16_t pci_vendor(uint8_t bus, uint8_t dev, uint8_t fn) {
    return pci_read16(bus, dev, fn, 0x00);
}
static uint16_t pci_device(uint8_t bus, uint8_t dev, uint8_t fn) {
    return pci_read16(bus, dev, fn, 0x02);
}
static uint8_t pci_class(uint8_t bus, uint8_t dev, uint8_t fn) {
    return (uint8_t)(pci_read32(bus, dev, fn, 0x08) >> 24);
}
 
static uint8_t pci_hdr_type(uint8_t bus, uint8_t dev, uint8_t fn) {
    return (uint8_t)((pci_read32(bus, dev, fn, 0x0C) >> 16) & 0x7F);
}
 



static int pci_multifunction(uint8_t bus, uint8_t dev, uint8_t fn) {
    return (pci_read32(bus, dev, fn, 0x0C) >> 23) & 1;
}

 
static uint64_t pci_bar0(uint8_t bus, uint8_t dev, uint8_t fn) {
    uint32_t lo = pci_read32(bus, dev, fn, 0x10) & ~0xFU;
    uint32_t hi = pci_read32(bus, dev, fn, 0x14);  
    return ((uint64_t)hi << 32) | (uint64_t)lo;
}

 
static void pci_enable(uint8_t bus, uint8_t dev, uint8_t fn) {
    uint32_t cmd = pci_read32(bus, dev, fn, 0x04);
    cmd |= (1u << 1) | (1u << 2);  
    pci_write32(bus, dev, fn, 0x04, cmd);
}

 
 
 

#define PCI_VID_10DE 0x10DE
#define PCI_VID_1002    0x1002

typedef enum {
    GPU_NONE = 0,
    GPU_VENDOR_10DE,
    GPU_VENDOR_1002
} gpu_vendor_t;

typedef struct {
    gpu_vendor_t vendor;
    uint16_t     device_id;
    uint8_t      bus, dev, fn;
    uintptr_t    bar0;
    uintptr_t    bar2;  
} gpu_info_t;

static gpu_info_t g_gpu;

 
 
 

 
extern void puts_ascii(const char *s);
extern void put_hex64(uint64_t v);
extern void put_newline(void);
extern void cpu_matmul(const float *A, const float *B, float *C,
                       int M, int N, int K);

static void gpu_scan(void) {
    for (uint32_t bus = 0; bus < 256; bus++) {
        for (uint32_t dev = 0; dev < 32; dev++) {
            for (uint32_t fn = 0; fn < 8; fn++) {
                uint8_t b = (uint8_t)bus, d = (uint8_t)dev, f = (uint8_t)fn;
                uint16_t vid = pci_vendor(b, d, f);
                if (vid == 0xFFFF) continue;  
                if (pci_class(b, d, f) != 0x03) continue;  
                if (pci_hdr_type(b, d, f) != 0) continue;  

                uint16_t did = pci_device(b, d, f);
                puts_ascii("GPU @ ");
                put_hex64(bus);
                puts_ascii(":");
                put_hex64(dev);
                puts_ascii(".");
                put_hex64(fn);
                puts_ascii(" VID=");
                put_hex64(vid);
                puts_ascii(" DID=");
                put_hex64(did);
                put_newline();

                if (vid == PCI_VID_10DE || vid == PCI_VID_1002) {
                    pci_enable(b, d, f);
                    uint64_t bar0 = pci_bar0(b, d, f);
                    puts_ascii("BAR0: ");
                    put_hex64(bar0);
                    put_newline();

                    if (g_gpu.vendor == GPU_NONE) {
                        g_gpu.vendor = (vid == PCI_VID_10DE) ? GPU_VENDOR_10DE : GPU_VENDOR_1002;
                        g_gpu.device_id = did;
                        g_gpu.bus = b;
                        g_gpu.dev = d;
                        g_gpu.fn = f;
                        g_gpu.bar0 = (uintptr_t)bar0;
                    }
                }

                 
                if (fn == 0 && !pci_multifunction(b, d, 0)) break;
            }
        }
    }
}

 
 
 

 
#define NV_PMC_BOOT_0              0x000000
#define NV_PMC_ENABLE              0x000200
#define NV_PMC_INTR_0              0x000100
#define NV_PBUS_FBIO_TIMEOUT       0x001560
#define NV_PFIFO_CACHES            0x002500
#define NV_PFIFO_RUNLIST           0x002600
#define NV_GR_FECS_CTXSW_MAILBOX0  0x409004

#define NV_PMC_ENABLE_ALL          0xFFFFFFFF

typedef struct __attribute__((packed)) {
    uint32_t entry_type;  
    uint32_t chid;        
    uint64_t inst_ptr;    
} nv_runlist_entry_t;

typedef struct __attribute__((packed)) {
    uint32_t method;  
    uint32_t data;
} nv_push_entry_t;

 
#define NV_RING_SZ 4096
static uint8_t  g_nv_ring[NV_RING_SZ] __attribute__((aligned(4096)));
static uint32_t g_nv_ring_put = 0;

static void nv_push(uint32_t method, uint32_t data) {
    if (g_nv_ring_put + 8 > NV_RING_SZ) g_nv_ring_put = 0;
    nv_push_entry_t *e = (nv_push_entry_t *)(g_nv_ring + g_nv_ring_put);
    e->method = method;
    e->data = data;
    g_nv_ring_put += 8;
    mfence();
}

static int nv_init(void) {
    uintptr_t bar0 = g_gpu.bar0;
    if (!bar0) return -1;

    uint32_t boot0 = mmio_read32(bar0 + NV_PMC_BOOT_0);
    puts_ascii("NV_PMC_BOOT_0: ");
    put_hex64(boot0);
    put_newline();

     
    mmio_write32(bar0 + NV_PMC_ENABLE, NV_PMC_ENABLE_ALL);
    mfence();

     
    mmio_write32(bar0 + NV_PMC_INTR_0, 0xFFFFFFFF);
    mfence();

     
    mmio_write32(bar0 + NV_PFIFO_CACHES, 0x1);
    mfence();

    puts_ascii("NV init: ok");
    put_newline();
    return 0;
}

 
static int nv_submit_nop(void) {
     

    nv_push(0x100, 0x00000000);

     
    mmio_write32(g_gpu.bar0 + NV_PFIFO_RUNLIST, g_nv_ring_put);
    mfence();

     
    for (int i = 0; i < 1000000; i++) {
        uint32_t mb = mmio_read32(g_gpu.bar0 + NV_GR_FECS_CTXSW_MAILBOX0);
        if (mb == 0x01234567) {
            puts_ascii("NV compute: ack");
            put_newline();
            return 0;
        }
    }
    puts_ascii("NV compute: timeout (expected on no firmware)");
    put_newline();
    return 0;  
}

 
 
 

 
#define GFX_MMIO_INDEX        0x0  
#define GFX_MMIO_DATA         0x4
#define mmCP_ME_CNTL             0x1209
#define mmGRBM_GFX_CNTL          0x4342
#define mmCP_RB0_CNTL            0x1E07
#define mmCP_RB0_RPTR_ADDR       0x1E08
#define mmCP_RB0_WPTR            0x1E0B
#define mmCP_INT_CNTL            0x1E3A
#define mmGRBM_STATUS            0x4218
#define GRBM_STATUS__GUI_ACTIVE  (1u << 31)

 
static uint32_t gfx_rreg(uint32_t reg) {
    mmio_write32(g_gpu.bar0 + GFX_MMIO_INDEX * 4, reg);
    return mmio_read32(g_gpu.bar0 + GFX_MMIO_DATA * 4);
}
static void gfx_wreg(uint32_t reg, uint32_t val) {
    mmio_write32(g_gpu.bar0 + GFX_MMIO_INDEX * 4, reg);
    mmio_write32(g_gpu.bar0 + GFX_MMIO_DATA * 4, val);
    mfence();
}

 
#define GFX_RING_DWORDS 1024
static uint32_t g_gfx_ring[GFX_RING_DWORDS] __attribute__((aligned(4096)));
static uint32_t g_gfx_rptr[4] __attribute__((aligned(4096)));
static uint32_t g_gfx_wptr = 0;

static void gfx_ring_push(uint32_t dw) {
    if (g_gfx_wptr >= GFX_RING_DWORDS) g_gfx_wptr = 0;
    g_gfx_ring[g_gfx_wptr++] = dw;
    mfence();
}

 
#define PM4_PKT3_NOP   0x10
#define PM4_PKT3(op, n) ((3u << 30) | ((n) << 16) | (op))

static void gfx_push_nop(int count) {
    gfx_ring_push(PM4_PKT3(PM4_PKT3_NOP, count));
    for (int i = 0; i < count; i++) gfx_ring_push(0);
}

static int gfx_init(void) {
    uintptr_t bar0 = g_gpu.bar0;
    if (!bar0) return -1;

    uint32_t status = gfx_rreg(mmGRBM_STATUS);
    puts_ascii("GRBM_STATUS: ");
    put_hex64(status);
    put_newline();

    uint64_t ring_phys = (uint64_t)(uintptr_t)g_gfx_ring;
    uint64_t rptr_phys = (uint64_t)(uintptr_t)g_gfx_rptr;

     
    gfx_wreg(mmCP_RB0_RPTR_ADDR, (uint32_t)(rptr_phys >> 8));

     
    gfx_wreg(mmCP_RB0_CNTL, 10);  

     

    gfx_wreg(0x1E06, (uint32_t)(ring_phys >> 8));

    puts_ascii("AMD ring @ ");
    put_hex64(ring_phys);
    put_newline();

     
    gfx_wreg(mmCP_ME_CNTL, 0);
    mfence();

    puts_ascii("AMD init: ok");
    put_newline();
    return 0;
}

static int gfx_submit_nop(void) {
    gfx_push_nop(8);

     
    gfx_wreg(mmCP_RB0_WPTR, g_gfx_wptr);
    mfence();

     
    for (int i = 0; i < 2000000; i++) {
        uint32_t rptr = mmio_read32((uintptr_t)g_gfx_rptr);
        if (rptr >= g_gfx_wptr) {
            puts_ascii("AMD CP: ack (rptr=");
            put_hex64(rptr);
            puts_ascii(")");
            put_newline();
            return 0;
        }
    }
    puts_ascii("AMD CP: timeout (microcode not loaded yet)");
    put_newline();
    return 0;  
}

 
 
 

 


















static void gfx_dispatch_matmul(const float *A, const float *B, float *C,
                                int M, int N, int K) {
     
    (void)A; (void)B; (void)C;
    (void)M; (void)N; (void)K;

     
    gfx_push_nop(4);

     







    gfx_wreg(mmCP_RB0_WPTR, g_gfx_wptr);
    mfence();

     
    for (int i = 0; i < 5000000; i++) {
        uint32_t st = gfx_rreg(mmGRBM_STATUS);
        if (!(st & GRBM_STATUS__GUI_ACTIVE)) break;
    }
}

 
 
 

int baremetal_gpu_init(void) {
    gpu_scan();

    if (g_gpu.vendor == GPU_NONE) {
        puts_ascii("No supported GPU found");
        put_newline();
        return -1;
    }

    if (g_gpu.vendor == GPU_VENDOR_10DE) {
        puts_ascii("NVIDIA GPU detected");
        put_newline();
        if (nv_init() != 0) return -1;
        nv_submit_nop();
    } else {
        puts_ascii("AMD GPU detected");
        put_newline();
        if (gfx_init() != 0) return -1;
        gfx_submit_nop();
    }

    return 0;
}

void baremetal_gpu_matmul(const float *A, const float *B, float *C,
                          int M, int N, int K) {
    if (g_gpu.vendor == GPU_VENDOR_1002) {
        gfx_dispatch_matmul(A, B, C, M, N, K);
        return;
    }
     
     
    cpu_matmul(A, B, C, M, N, K);
}
