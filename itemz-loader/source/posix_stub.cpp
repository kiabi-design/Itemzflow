/*
 * Minimal POSIX/system call stubs for OpenOrbis toolchain
 * Provides implementations for functions required by libc/libc++
 * when linking with -nostdlib
 * Based on ps4_stubs.cpp from main app
 */

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#include <time.h>
#include <pthread.h>
#include <signal.h>
#include <dirent.h>
#include <sys/resource.h>
#include <sys/socket.h>
#include <sys/uio.h>
#include <sys/mman.h>
#include <sys/statfs.h>
#include <sched.h>
#include "../include/Header.h"

// Exception handling frame symbols (required by libc++ unwinder)
extern "C" {
    void* __eh_frame_start = NULL;
    void* __eh_frame_end = NULL;
    void* __eh_frame_hdr_start = NULL;
    void* __eh_frame_hdr_end = NULL;
}

// Error handling - errno location
extern "C" int* __error(void) {
    static int errno_val = 0;
    return &errno_val;
}

// ============================================================
// Missing C library functions (referenced by toolchain libc.a)
// These are required when linking with -nostdlib
// ============================================================

// Process exit
void _exit(int status) {
    (void)status;
    while (1) {}
}

void _Exit(int status) {
    (void)status;
    while (1) {}
}

// Signal handling
int raise(int sig) {
    (void)sig;
    return 0;
}

int sigaction(int signum, const struct sigaction* act, struct sigaction* oldact) {
    (void)signum;
    (void)act;
    (void)oldact;
    return 0;
}

// File I/O
extern "C" int _read(int fd, void* buf, size_t count) {
    (void)fd; (void)buf; (void)count;
    return -1;
}

extern "C" int _write(int fd, const void* buf, size_t count) {
    (void)fd; (void)buf; (void)count;
    return -1;
}

extern "C" ssize_t _readv(int fd, const struct iovec* iov, int iovcnt) {
    (void)fd; (void)iov; (void)iovcnt;
    return -1;
}

extern "C" ssize_t _writev(int fd, const struct iovec* iov, int iovcnt) {
    (void)fd; (void)iov; (void)iovcnt;
    return -1;
}

extern "C" int _ioctl(int fd, unsigned long request, ...) {
    (void)fd; (void)request;
    return -1;
}

extern "C" int _fcntl(int fd, int cmd, ...) {
    (void)fd; (void)cmd;
    return -1;
}

int close(int fd) {
    (void)fd;
    return 0;
}

off_t lseek(int fd, off_t offset, int whence) {
    (void)fd; (void)offset; (void)whence;
    return -1;
}

// File status
int fstat(int fd, struct stat* buf) {
    (void)fd; (void)buf;
    return -1;
}

int stat(const char* path, struct stat* buf) {
    (void)path; (void)buf;
    return -1;
}

int _fstatfs(int fd, struct statfs* buf) {
    (void)fd; (void)buf;
    return -1;
}

// Directory reading
int getdents(int fd, struct dirent* buf, size_t nbytes) {
    (void)fd; (void)buf; (void)nbytes;
    return 0;
}

// Time
int _nanosleep(const struct timespec* req, struct timespec* rem) {
    (void)req; (void)rem;
    return 0;
}

int clock_gettime(clockid_t clk_id, struct timespec* tp) {
    (void)clk_id; (void)tp;
    return 0;
}

// Memory management
extern "C" int madvise(void* addr, size_t length, int advice) {
    (void)addr; (void)length; (void)advice;
    return 0;
}

extern "C" void* mmap(void* addr, size_t length, int prot, int flags, int fd, off_t offset) {
    (void)addr; (void)length; (void)prot; (void)flags; (void)fd; (void)offset;
    return MAP_FAILED;
}

extern "C" int munmap(void* addr, size_t length) {
    (void)addr; (void)length;
    return 0;
}

// Thread yielding
int sched_yield(void) {
    return 0;
}

// Socket functions
extern "C" int connect(int sockfd, const struct sockaddr* addr, socklen_t addrlen) {
    (void)sockfd; (void)addr; (void)addrlen;
    return -1;
}

extern "C" int __sys_socketex(int domain, int type, int protocol, int flags) {
    (void)domain; (void)type; (void)protocol; (void)flags;
    return -1;
}

extern "C" ssize_t sendto(int sockfd, const void *buf, size_t len, int flags,
                          const struct sockaddr *dest_addr, socklen_t addrlen) {
    (void)sockfd; (void)buf; (void)len; (void)flags; (void)dest_addr; (void)addrlen;
    return -1;
}

extern "C" ssize_t recvfrom(int sockfd, void *__restrict buf, size_t len, int flags,
                            struct sockaddr *__restrict src_addr, socklen_t *__restrict addrlen) {
    (void)sockfd; (void)buf; (void)len; (void)flags; (void)src_addr; (void)addrlen;
    return -1;
}

// System control
extern "C" int sysctlbyname(const char* name, void* oldp, size_t* oldlenp, const void* newp, size_t newlen) {
    (void)name; (void)oldp; (void)oldlenp; (void)newp; (void)newlen;
    return -1;
}

// Resource limits
int getrlimit(int resource, struct rlimit* rlim) {
    (void)resource; (void)rlim;
    return 0;
}

// File operations
int open(const char* path, int flags, ...) {
    (void)path; (void)flags;
    return -1;
}

int mkdir(const char* path, mode_t mode) {
    (void)path; (void)mode;
    return 0;
}

int rmdir(const char* path) {
    (void)path;
    return 0;
}

int unlink(const char* path) {
    (void)path;
    return 0;
}

int rename(const char* oldpath, const char* newpath) {
    (void)oldpath; (void)newpath;
    return 0;
}

int chmod(const char* path, mode_t mode) {
    (void)path; (void)mode;
    return 0;
}

int fchmod(int fd, mode_t mode) {
    (void)fd; (void)mode;
    return 0;
}

int ftruncate(int fd, off_t length) {
    (void)fd; (void)length;
    return 0;
}

int truncate(const char* path, off_t length) {
    (void)path; (void)length;
    return 0;
}

int chdir(const char* path) {
    (void)path;
    return 0;
}

char* getcwd(char* buf, size_t size) {
    (void)buf; (void)size;
    return NULL;
}

int fchown(int fd, uid_t owner, gid_t group) {
    (void)fd; (void)owner; (void)group;
    return 0;
}

int chown(const char* path, uid_t owner, gid_t group) {
    (void)path; (void)owner; (void)group;
    return 0;
}

int utimes(const char* path, const struct timeval* times) {
    (void)path; (void)times;
    return 0;
}

uid_t getuid(void) {
    return 0;
}

pid_t getpid(void) {
    return 1;
}

// Backtrace
int backtrace(void** buffer, int size) {
    (void)buffer; (void)size;
    return 0;
}

// Mount
extern "C" int nmount(struct iovec* iov, unsigned long iovlen, int flags) {
    (void)iov; (void)iovlen; (void)flags;
    return -1;
}

// cpuset
typedef uint64_t cpuset_t;
typedef uint32_t cpuwhich_t;

int cpuset_getaffinity(cpuwhich_t which, id_t id, size_t cpuset_size, cpuset_t* cpuset) {
    (void)which; (void)id; (void)cpuset_size; (void)cpuset;
    return 0;
}

// ============================================================
// libkernel implementations
// ============================================================

uint64_t sceKernelGetDirectMemorySize(void) {
    return 0;
}

int sceKernelLoadStartModule(const char* path, int flags, void* options, int* module_id, int unk1, int unk2) {
    (void)path; (void)flags; (void)options; (void)module_id; (void)unk1; (void)unk2;
    return 1; // Return positive for success (module ID)
}

// ============================================================
// libSceLncUtil / libSceSystemService implementations
// ============================================================

uint32_t sceLncUtilLaunchApp(const char* tid, const char* argv[], LncAppParam* param) {
    (void)tid; (void)argv; (void)param;
    return 0;
}

int sceLncUtilGetAppId(const char* tid) {
    (void)tid;
    return 0;
}

// System Service stubs (referenced by main.c, daemon.cpp)
int32_t sceSystemServiceHideSplashScreen(void) {
    return 0;
}

int sceSystemServiceLoadExec(const char* eboot, const char* argv[]) {
    (void)eboot; (void)argv;
    return 0;
}

int32_t sceSystemServiceParamGetInt(int32_t paramId, int32_t* value) {
    (void)paramId; (void)value;
    return 0;
}

// Common Dialog stubs (referenced by msgs.c, main.c)
int sceCommonDialogInitialize(void) {
    return 0;
}

// Msg Dialog stubs (referenced by msgs.c)
int sceMsgDialogInitialize(void) {
    return 0;
}

int sceMsgDialogTerminate(void) {
    return 0;
}

int sceMsgDialogOpen(void* param) {
    (void)param;
    return 1; // Return positive for success
}

int sceMsgDialogUpdateStatus(void) {
    return 2; // ORBIS_COMMON_DIALOG_STATUS_FINISHED
}

int sceMsgDialogGetResult(void* result) {
    (void)result;
    return 0;
}

void OrbisMsgDialogParamInitialize(void* param) {
    (void)param;
}

int sceKernelDebugOutText(int channel, const char* text) {
    (void)channel; (void)text;
    return 0;
}

// Network stubs (referenced by main.c)
int netInit(void) {
    return 0;
}

int download_file(int libnetMemId, int libhttpCtxId, const char* src, const char* dst) {
    (void)libnetMemId; (void)libhttpCtxId; (void)src; (void)dst;
    return 0;
}

int pingtest(int libnetMemId, int libhttpCtxId, const char* src) {
    (void)libnetMemId; (void)libhttpCtxId; (void)src;
    return 0;
}

// Sysmodule stubs (referenced by msgs.c, app.cpp, main.c)
int sceSysmoduleLoadModule(int id) {
    (void)id;
    return 0;
}

int sceSysmoduleUnloadModule(int id) {
    (void)id;
    return 0;
}

int sceSysmoduleIsLoaded(int id) {
    (void)id;
    return 1; // Return 1 for loaded
}

int sceSysmoduleLoadModuleInternal(uint32_t internal_id) {
    (void)internal_id;
    return 0;
}

// ============================================================
// libkernel implementations (kernel wrappers for POSIX)
// ============================================================

extern "C" int sceKernelOpen(const char* path, int flags, int mode) {
    (void)path; (void)flags; (void)mode;
    return -1;
}

extern "C" ssize_t sceKernelWrite(int fd, const void* buf, size_t count) {
    (void)fd; (void)buf; (void)count;
    return -1;
}

extern "C" int sceKernelClose(int fd) {
    (void)fd;
    return 0;
}

extern "C" ssize_t sceKernelRead(int fd, void* buf, size_t count) {
    (void)fd; (void)buf; (void)count;
    return -1;
}

// POSIX write wrapper (calls _write)
extern "C" ssize_t write(int fd, const void* buf, size_t count) {
    return _write(fd, buf, count);
}

// Backtrace/Debug stubs
int sceKernelBacktraceSelf(void** frames, size_t frames_size, unsigned int* nb_frames, int flags) {
    (void)frames; (void)frames_size; (void)nb_frames; (void)flags;
    return 0;
}

typedef struct {
    void* unk01;
    void* unk02;
    off_t offset;
    int unk04;
    int unk05;
    unsigned isFlexibleMemory : 1;
    unsigned isDirectMemory : 1;
    unsigned isStack : 1;
    unsigned isPooledMemory : 1;
    unsigned isCommitted : 1;
    char name[32];
} SceKernelVirtualQueryInfo;

int sceKernelVirtualQuery(void* addr, int flags, SceKernelVirtualQueryInfo* info, size_t info_size) {
    (void)addr; (void)flags; (void)info; (void)info_size;
    return 0;
}

int sceKernelDlsym(int module_id, const char* symbol, void** out_ptr) {
    (void)module_id; (void)symbol; (void)out_ptr;
    return 0;
}