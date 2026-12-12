/*
 * Minimal libkernel.h stub for OpenOrbis toolchain
 * Provides kernel system call wrappers
 */

#ifndef LIBKERNEL_H
#define LIBKERNEL_H

#include <stddef.h>
#include <stdint.h>
#include <sys/types.h>

#ifdef __cplusplus
extern "C" {
#endif

// Kernel functions
int sceKernelSleep(uint64_t microseconds);
int sceKernelUsleep(uint64_t microseconds);
int sceKernelNanosleep(const struct timespec* rqtp, struct timespec* rmtp);

// Process/thread functions
int sceKernelCreateThread(const char* name, void* entry, int priority, size_t stack_size, uint32_t flags, void* arg, int* thread_id);
int sceKernelStartThread(int thread_id, size_t arg_size, void* arg);
int sceKernelWaitThreadEnd(int thread_id, int* status, void* timeout);
int sceKernelExitThread(int status);
int sceKernelDeleteThread(int thread_id);

// Mutex functions
int sceKernelCreateMutex(const char* name, int attr, int init_val, void* options, int* mutex_id);
int sceKernelLockMutex(int mutex_id, int count, void* timeout);
int sceKernelUnlockMutex(int mutex_id, int count);
int sceKernelDeleteMutex(int mutex_id);

// Semaphore functions
int sceKernelCreateSema(const char* name, int attr, int init_val, int max_val, void* options, int* sema_id);
int sceKernelWaitSema(int sema_id, int count, void* timeout);
int sceKernelSignalSema(int sema_id, int count);
int sceKernelDeleteSema(int sema_id);

// Event flag functions
int sceKernelCreateEventFlag(const char* name, int attr, int init_val, void* options, int* evf_id);
int sceKernelSetEventFlag(int evf_id, int bits);
int sceKernelClearEventFlag(int evf_id, int bits);
int sceKernelWaitEventFlag(int evf_id, int bits, int wait_mode, int* result, void* timeout);
int sceKernelDeleteEventFlag(int evf_id);

// Message queue functions
int sceKernelCreateMsgPipe(const char* name, int attr, int num_msgs, size_t msg_size, void* options, int* msg_pipe_id);
int sceKernelSendMsgPipe(int msg_pipe_id, const void* msg, size_t msg_size, int priority, void* timeout);
int sceKernelReceiveMsgPipe(int msg_pipe_id, void* msg, size_t msg_size, void* timeout);
int sceKernelDeleteMsgPipe(int msg_pipe_id);

// Timer functions
int sceKernelCreateTimer(const char* name, int attr, void* options, int* timer_id);
int sceKernelSetTimer(int timer_id, uint64_t initial, uint64_t interval);
int sceKernelStartTimer(int timer_id);
int sceKernelStopTimer(int timer_id);
int sceKernelDeleteTimer(int timer_id);

// Module functions
int sceKernelLoadModule(const char* path, int flags, void* options, int* module_id);
int sceKernelLoadStartModule(const char* path, int flags, void* options, int* module_id, int unk1, int unk2);
int sceKernelStartModule(int module_id, size_t arg_size, void* arg, int* status, void* options);
int sceKernelStopModule(int module_id, size_t arg_size, void* arg, int* status, void* options);
int sceKernelUnloadModule(int module_id);

// DLSym function
int sceKernelDlsym(int module_id, const char* symbol, void** out_ptr);

// Debug/backtrace functions
typedef struct {
    void* sp;
    void* pc;
} SceKernelCallFrame;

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

// Aliases for legacy code
typedef SceKernelCallFrame callframe_t;
typedef SceKernelVirtualQueryInfo OrbisKernelVirtualQueryInfo;

int sceKernelBacktraceSelf(SceKernelCallFrame* frames, size_t frames_size, unsigned int* nb_frames, int flags);
int sceKernelVirtualQuery(void* addr, int flags, SceKernelVirtualQueryInfo* info, size_t info_size);

// Memory functions
void* sceKernelAlloc(size_t size, int alignment, int flags, void* options);
void sceKernelFree(void* ptr);

// System functions
int sceKernelReboot(void);
int sceKernelPowerOff(void);
int sceKernelGetProcessId(void);
int sceKernelGetThreadId(void);

// File I/O functions (kernel wrappers)
int sceKernelOpen(const char* path, int flags, int mode);
int sceKernelClose(int fd);
ssize_t sceKernelRead(int fd, void* buf, size_t count);
ssize_t sceKernelWrite(int fd, const void* buf, size_t count);

// Memory functions
uint64_t sceKernelGetDirectMemorySize(void);

// Time functions
uint64_t sceKernelGetProcessTime(void);
uint64_t sceKernelGetSystemTime(void);
int sceKernelGetTime(struct timespec* ts);

// Filesystem mount (FreeBSD nmount syscall)
#include <sys/uio.h>
int nmount(struct iovec* iov, size_t niov, int flags);

#ifdef __cplusplus
}
#endif

#endif // LIBKERNEL_H