 





















#ifndef VBS_PORT_H
#define VBS_PORT_H

#include "vbs_preamble.h"
#include <ctype.h>

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <direct.h>    
#include <malloc.h>    
#include <sys/stat.h>  
#define VBS_DYLIB_EXT ".dll"
#elif defined(__APPLE__)
#define VBS_DYLIB_EXT ".dylib"
#include <sys/sysctl.h>  
#else
#define VBS_DYLIB_EXT ".so"
#endif

#if !defined(_WIN32)
#include <dlfcn.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#endif

 


static inline double vbs_now_sec(void) {
#if defined(_WIN32)
    static LARGE_INTEGER freq;
    static int have_freq = 0;
    LARGE_INTEGER now;
    if (!have_freq) {
        QueryPerformanceFrequency(&freq);
        have_freq = 1;
    }
    QueryPerformanceCounter(&now);
    return freq.QuadPart ? (double)now.QuadPart / (double)freq.QuadPart : 0.0;
#else
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec / 1e9;
#endif
}

 



static inline double vbs_wall_sec(void) {
#if defined(_WIN32)
    FILETIME ft;
    ULARGE_INTEGER u;
    GetSystemTimeAsFileTime(&ft);
    u.LowPart = ft.dwLowDateTime;
    u.HighPart = ft.dwHighDateTime;
     

    return (double)u.QuadPart / 1e7 - 11644473600.0;
#else
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec / 1e9;
#endif
}

 



static inline void *vbs_dlopen(const char *path, int now) {
#if defined(_WIN32)
    (void)now;
    return (void *)LoadLibraryA(path);
#else
    return dlopen(path, now ? (RTLD_NOW | RTLD_LOCAL) : RTLD_LAZY);
#endif
}

static inline void *vbs_dlsym(void *handle, const char *name) {
#if defined(_WIN32)
    return (void *)(uintptr_t)GetProcAddress((HMODULE)handle, name);
#else
    return dlsym(handle, name);
#endif
}

static inline void vbs_dlclose(void *handle) {
    if (!handle) return;
#if defined(_WIN32)
    FreeLibrary((HMODULE)handle);
#else
    dlclose(handle);
#endif
}

 

static inline const char *vbs_dlerror(void) {
#if defined(_WIN32)
    static char buf[512];
    DWORD e = GetLastError();
    if (e == 0) return "unknown error";
    if (FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
                       NULL, e, 0, buf, (DWORD)sizeof(buf), NULL) == 0)
        snprintf(buf, sizeof(buf), "error %lu", (unsigned long)e);
    return buf;
#else
    const char *e = dlerror();
    return e ? e : "unknown error";
#endif
}

 



static inline unsigned int vbs_cpu_count(void) {
#if defined(_WIN32)
    SYSTEM_INFO si;
    GetSystemInfo(&si);
    return si.dwNumberOfProcessors > 0 ? (unsigned int)si.dwNumberOfProcessors : 1;
#else
    long c = sysconf(_SC_NPROCESSORS_ONLN);
    return c > 0 ? (unsigned int)c : 1;
#endif
}

static inline uint64_t vbs_ram_bytes(void) {
#if defined(_WIN32)
    MEMORYSTATUSEX ms;
    ms.dwLength = sizeof(ms);
    if (GlobalMemoryStatusEx(&ms) && ms.ullTotalPhys > 0)
        return (uint64_t)ms.ullTotalPhys;
    return 1ULL << 30;
#else
    long pages = sysconf(_SC_PHYS_PAGES);
    long page_size = sysconf(_SC_PAGESIZE);
    if (pages > 0 && page_size > 0)
        return (uint64_t)pages * (uint64_t)page_size;
    return 1ULL << 30;
#endif
}

 


static inline int vbs_setenv(const char *name, const char *value) {
#if defined(_WIN32)
    return SetEnvironmentVariableA(name, value) ? 0 : -1;
#else
    return setenv(name, value, 1);
#endif
}

static inline int vbs_unsetenv(const char *name) {
#if defined(_WIN32)
    return SetEnvironmentVariableA(name, NULL) ? 0 : -1;
#else
    return unsetenv(name);
#endif
}

 



static inline char *vbs_strdup(const char *s) {
    if (!s) return NULL;
    size_t n = strlen(s) + 1;
    char *d = (char *)malloc(n);
    if (d) memcpy(d, s, n);
    return d;
}

static inline int vbs_strncasecmp(const char *a, const char *b, size_t n) {
    while (n-- > 0) {
        unsigned char ca = (unsigned char)*a++;
        unsigned char cb = (unsigned char)*b++;
        int d = tolower(ca) - tolower(cb);
        if (d != 0) return d;
        if (ca == '\0') return 0;
    }
    return 0;
}

static inline char *vbs_strtok_r(char *s, const char *delim, char **save) {
    char *p = s ? s : *save;
    char *tok;
    if (!p) return NULL;
    p += strspn(p, delim);
    if (*p == '\0') {
        *save = p;
        return NULL;
    }
    tok = p;
    p += strcspn(p, delim);
    if (*p != '\0') *p++ = '\0';
    *save = p;
    return tok;
}

 


static inline int vbs_mkdir(const char *path) {
#if defined(_WIN32)
    return _mkdir(path);
#else
    return mkdir(path, 0755);
#endif
}

 



static inline void vbs_mkdir_p(const char *dir) {
    char tmp[1200];
    snprintf(tmp, sizeof(tmp), "%s", dir);
    for (char *p = tmp + 1; *p; p++) {
        if (*p == '/') {
            *p = '\0';
            vbs_mkdir(tmp);
            *p = '/';
        }
    }
    vbs_mkdir(tmp);
}

 
static inline int vbs_stat_exists(const char *path) {
#if defined(_WIN32)
    struct _stat64 st;
    return _stat64(path, &st) == 0;
#else
    struct stat st;
    return stat(path, &st) == 0;
#endif
}

 
static inline int vbs_stat_size(const char *path, size_t *out) {
#if defined(_WIN32)
    struct _stat64 st;
    if (_stat64(path, &st) != 0) return -1;
    *out = (size_t)st.st_size;
    return 0;
#else
    struct stat st;
    if (stat(path, &st) != 0) return -1;
    *out = (size_t)st.st_size;
    return 0;
#endif
}

 

static inline unsigned long vbs_getpid(void) {
#if defined(_WIN32)
    return (unsigned long)GetCurrentProcessId();
#else
    return (unsigned long)getpid();
#endif
}

 




static inline int vbs_is_little_endian(void) {
    const uint32_t t = 1;
    return *(const unsigned char *)&t == 1;
}

 



static inline uint32_t vbs_xorshift32_next(uint32_t *state) {
    uint32_t x = *state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = x;
    return x;
}

 





#define VBS_MMAP_OK 0
#define VBS_MMAP_ERR_OPEN 1  
#define VBS_MMAP_ERR_SIZE 2  
#define VBS_MMAP_ERR_MAP 3   

typedef struct {
    void *ptr;      
    uint64_t size;  
#if defined(_WIN32)
    void *win_file;     
    void *win_mapping;  
#else
    int fd;  
#endif
} vbs_mmap_t;

static inline void vbs_mmap_init(vbs_mmap_t *m) {
    m->ptr = NULL;
    m->size = 0;
#if defined(_WIN32)
    m->win_file = NULL;
    m->win_mapping = NULL;
#else
    m->fd = -1;
#endif
}

#if defined(_WIN32)
 





static inline int vbs_win_map_handle(void *handle, bool writable,
                                     uint64_t map_size, vbs_mmap_t *m) {
    HANDLE h = (HANDLE)handle;
    HANDLE map = CreateFileMappingA(h, NULL,
                                    writable ? PAGE_READWRITE : PAGE_READONLY,
                                    (DWORD)(map_size >> 32),
                                    (DWORD)(map_size & 0xFFFFFFFFu), NULL);
    void *view;
    if (!map) {
        CloseHandle(h);
        return VBS_MMAP_ERR_MAP;
    }
    view = MapViewOfFile(map, writable ? FILE_MAP_WRITE : FILE_MAP_READ, 0, 0, 0);
    if (!view) {
        CloseHandle(map);
        CloseHandle(h);
        return VBS_MMAP_ERR_MAP;
    }
    m->win_file = handle;
    m->win_mapping = (void *)map;
    m->ptr = view;
    m->size = map_size;
    return VBS_MMAP_OK;
}
#else
 



static inline int vbs_fd_map(int fd, bool writable, uint64_t size,
                                   vbs_mmap_t *m) {
    void *p = mmap(NULL, (size_t)size,
                   writable ? (PROT_READ | PROT_WRITE) : PROT_READ,
                   writable ? MAP_SHARED : MAP_PRIVATE, fd, 0);
    if (p == MAP_FAILED) {
        close(fd);
        return VBS_MMAP_ERR_MAP;
    }
    m->fd = fd;
    m->ptr = p;
    m->size = size;
    return VBS_MMAP_OK;
}
#endif

 
static inline int vbs_mmap_open_ro(const char *path, vbs_mmap_t *m) {
    vbs_mmap_init(m);
#if defined(_WIN32)
    {
        HANDLE h = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, NULL,
                               OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
        LARGE_INTEGER sz;
        if (h == INVALID_HANDLE_VALUE) return VBS_MMAP_ERR_OPEN;
        if (!GetFileSizeEx(h, &sz) || sz.QuadPart <= 0) {
            CloseHandle(h);
            return VBS_MMAP_ERR_SIZE;
        }
        return vbs_win_map_handle((void *)h, false, (uint64_t)sz.QuadPart, m);
    }
#else
    {
        int fd = open(path, O_RDONLY);
        struct stat st;
        if (fd < 0) return VBS_MMAP_ERR_OPEN;
        if (fstat(fd, &st) != 0 || st.st_size <= 0) {
            close(fd);
            return VBS_MMAP_ERR_SIZE;
        }
        return vbs_fd_map(fd, false, (uint64_t)st.st_size, m);
    }
#endif
}

 

static inline int vbs_mmap_create_rw(const char *path, uint64_t size, vbs_mmap_t *m) {
    vbs_mmap_init(m);
    if (size == 0) return VBS_MMAP_ERR_SIZE;
#if defined(_WIN32)
    {
        HANDLE h = CreateFileA(path, GENERIC_READ | GENERIC_WRITE, 0, NULL,
                               CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
        LARGE_INTEGER li;
        if (h == INVALID_HANDLE_VALUE) return VBS_MMAP_ERR_OPEN;
        li.QuadPart = (LONGLONG)size;
        if (!SetFilePointerEx(h, li, NULL, FILE_BEGIN) || !SetEndOfFile(h)) {
            CloseHandle(h);
            return VBS_MMAP_ERR_SIZE;
        }
        return vbs_win_map_handle((void *)h, true, size, m);
    }
#else
    {
        int fd = open(path, O_RDWR | O_CREAT, 0600);
        if (fd < 0) return VBS_MMAP_ERR_OPEN;
        if (ftruncate(fd, (off_t)size) != 0) {
            close(fd);
            return VBS_MMAP_ERR_SIZE;
        }
        return vbs_fd_map(fd, true, size, m);
    }
#endif
}

static inline void vbs_mmap_close(vbs_mmap_t *m) {
    if (!m) return;
#if defined(_WIN32)
    if (m->ptr) UnmapViewOfFile(m->ptr);
    if (m->win_mapping) CloseHandle((HANDLE)m->win_mapping);
    if (m->win_file) CloseHandle((HANDLE)m->win_file);
#else
     



    if (m->ptr) {
        munmap(m->ptr, (size_t)m->size);
        if (m->fd >= 0) close(m->fd);
    }
#endif
    vbs_mmap_init(m);
}

 


static inline int vbs_aligned_alloc(void **out, size_t alignment, size_t size) {
#if defined(_WIN32)
    *out = _aligned_malloc(size, alignment);
    return *out ? 0 : -1;
#else
    return posix_memalign(out, alignment, size);
#endif
}

static inline void vbs_aligned_free(void *p) {
#if defined(_WIN32)
    _aligned_free(p);
#else
    free(p);
#endif
}

 


static inline const char *vbs_temp_dir(char *buf, size_t cap) {
#if defined(_WIN32)
    DWORD n = GetTempPathA((DWORD)cap, buf);
    size_t len;
    if (n == 0 || n >= cap) {
        snprintf(buf, cap, ".");
        return buf;
    }
    len = strlen(buf);
    while (len > 1 && (buf[len - 1] == '\\' || buf[len - 1] == '/'))
        buf[--len] = '\0';
    return buf;
#else
    const char *t = getenv("TMPDIR");
    if (!t || !*t) t = "/tmp";
    snprintf(buf, cap, "%s", t);
    return buf;
#endif
}

 


static inline void vbs_join_suffix(char *buf, size_t cap, const char *dir, const char *suffix) {
    size_t sl;
    if (cap == 0) return;
    sl = strlen(suffix);
    if (cap <= sl + 1) {
        buf[0] = '\0';
        return;
    }
    snprintf(buf, cap, "%.*s%s", (int)(cap - sl - 1), dir, suffix);
}

 


static inline void vbs_default_cache_dir(char *buf, size_t cap) {
    char tmp[512];
    vbs_temp_dir(tmp, sizeof tmp);
    vbs_join_suffix(buf, cap, tmp, "/verum_cache");
}

static inline void vbs_default_swap_path(char *buf, size_t cap) {
    char tmp[512];
    vbs_temp_dir(tmp, sizeof tmp);
    vbs_join_suffix(buf, cap, tmp, "/verum_swap.bin");
}

#if defined(_WIN32)
 


static inline int vbs_exe_path(char *buf, size_t cap) {
    DWORD n = GetModuleFileNameA(NULL, buf, (DWORD)cap);
    return (n > 0 && n < cap) ? 0 : -1;
}
#endif

#endif  
