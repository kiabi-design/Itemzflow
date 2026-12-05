/*
 * PS4 System Call Stubs for OpenOrbis toolchain
 * Provides minimal implementations for PS4 SDK functions used by Itemzflow
 * Only defines functions NOT provided by the OpenOrbis toolchain headers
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
#include <errno.h>
#include <dirent.h>
#include <math.h>
#include <setjmp.h>
#include <stdarg.h>
#include <ctype.h>
#include <locale.h>
#include <wchar.h>
#include <sys/resource.h>
#include <sys/socket.h>
#include <sys/uio.h>

// Define cpuset types for cpuset_getaffinity (not provided by toolchain)
typedef uint64_t cpuset_t;
typedef uint32_t cpuwhich_t;

#include "defines.h"
#include "dialog.h"
#include "orbisAudio.h"
#include "libScePad.h"
#include "orbisGl.h"
#include "libtag/fileref.h"

// ============================================================
// ScePad (Controller) Stubs
// ============================================================

int scePadInit(void) {
    return 0;
}

void scePadTerm(void) {
}

int scePadOpen(int port, int unk, int unk2, void* unk3) {
    return 0;
}

int scePadClose(int handle) {
    return 0;
}

int scePadReadState(int handle, void* state) {
    return 0;
}

OrbisPadConfig* scePadGetConf(void) {
    static OrbisPadConfig config = {0};
    config.port = 0;
    config.unk1 = 0;
    config.unk2 = 0;
    config.unk3 = 0;
    return &config;
}

// ============================================================
// SceMsgDialog (Message Dialog) Stubs
// ============================================================

int sceMsgDialogInitialize(void) {
    return 0;
}

void sceMsgDialogTerminate(void) {
}

int sceMsgDialogOpen(const OrbisMsgDialogParam* param) {
    (void)param;
    return 0;
}

int sceMsgDialogClose(void) {
    return 0;
}

OrbisCommonDialogStatus sceMsgDialogUpdateStatus(void) {
    return ORBIS_COMMON_DIALOG_STATUS_FINISHED;
}

int sceMsgDialogGetResult(OrbisMsgDialogResult* result) {
    if (result) {
        result->buttonId = 0;
    }
    return 0;
}

int sceMsgDialogAbort(void) {
    return 0;
}

int sceMsgDialogGetDefaultParam(OrbisMsgDialogParam* param, OrbisMsgDialogMode mode) {
    (void)param;
    (void)mode;
    return 0;
}

// ============================================================
// SceImeDialog (IME Dialog) Stubs - matching dialog.h API
// ============================================================

int sceImeDialogInit(const OrbisImeDialogParam* param, void* unk) {
    (void)param;
    (void)unk;
    return 0;
}

int sceImeDialogGetStatus(void) {
    return ORBIS_IME_DIALOG_STATUS_FINISHED;
}

int sceImeDialogGetResult(OrbisImeDialogResult* result) {
    if (result) {
        result->endstatus = ORBIS_IME_DIALOG_END_STATUS_OK;
    }
    return 0;
}

int sceImeDialogTerm(void) {
    return 0;
}

void OrbisImeDialogParamInitialize(OrbisImeDialogParam* param) {
    if (param) {
        param->size = sizeof(OrbisImeDialogParam);
        param->maxTextLength = 256;
        param->type = ORBIS_IME_TYPE_BASIC_LATIN;
        param->enterLabel = ORBIS_IME_ENTER_LABEL_DEFAULT;
    }
}

// ============================================================
// SceAudioOut / orbisAudio Stubs
// ============================================================

int sceAudioOutInitialize(void) {
    return 0;
}

void sceAudioOutTerminate(void) {
}

int sceAudioOutOpenPort(int port_type, int buffer_size, int sample_rate, int* port_id) {
    (void)port_type;
    (void)buffer_size;
    (void)sample_rate;
    if (port_id) *port_id = 0;
    return 0;
}

int sceAudioOutClosePort(int port_id) {
    (void)port_id;
    return 0;
}

int sceAudioOutOutput(int port_id, const void* data) {
    (void)port_id;
    (void)data;
    return 0;
}

int sceAudioOutGetPortStatus(int port_id) {
    (void)port_id;
    return 0;
}

int sceAudioOutSetVolume(int port_id, int left_volume, int right_volume) {
    (void)port_id;
    (void)left_volume;
    (void)right_volume;
    return 0;
}

int sceAudioOutPausePort(int port_id) {
    (void)port_id;
    return 0;
}

int sceAudioOutResumePort(int port_id) {
    (void)port_id;
    return 0;
}

// orbisAudio stubs
OrbisAudioSample* orbisAudioCreateSample(int frequency, int bits, int channels, const void* data, int size) {
    (void)frequency;
    (void)bits;
    (void)channels;
    (void)data;
    (void)size;
    return NULL;
}

void orbisAudioDestroySample(OrbisAudioSample* sample) {
    (void)sample;
}

int orbisAudioPlaySample(OrbisAudioSample* sample, int loop) {
    (void)sample;
    (void)loop;
    return 0;
}

int orbisAudioStopSample(OrbisAudioSample* sample) {
    (void)sample;
    return 0;
}

int orbisAudioSetVolume(OrbisAudioSample* sample, float volume) {
    (void)sample;
    (void)volume;
    return 0;
}

int orbisAudioSetPan(OrbisAudioSample* sample, float pan) {
    (void)sample;
    (void)pan;
    return 0;
}

int orbisAudioSetFrequency(OrbisAudioSample* sample, float frequency) {
    (void)sample;
    (void)frequency;
    return 0;
}

int orbisAudioSetCallback(OrbisAudioCallback callback, void* userdata) {
    (void)callback;
    (void)userdata;
    return 0;
}

// ============================================================
// SceSysmodule Stubs
// ============================================================

int sceSysmoduleLoadModule(int module) {
    (void)module;
    return 0;
}

int sceSysmoduleUnloadModule(int module) {
    (void)module;
    return 0;
}

int sceSysmoduleGetStatus(int module) {
    (void)module;
    return 0;
}

// ============================================================
// SceSystemService Stubs
// ============================================================

int sceSystemServiceGetEntitlementInfo(int type, void* info) {
    (void)type;
    (void)info;
    return 0;
}

// ============================================================
// SceNet Stubs
// ============================================================

int sceNetInit(void) {
    return 0;
}

void sceNetTerm(void) {
}

int sceNetCtlInetGetInfo(int info_id, void* info) {
    (void)info_id;
    (void)info;
    return 0;
}

// ============================================================
// SceUserService Stubs
// ============================================================

int sceUserServiceInitialize(int unk) {
    (void)unk;
    return 0;
}

int sceUserServiceGetLoginUserIdList(int* user_ids, int* count) {
    (void)user_ids;
    if (count) *count = 0;
    return 0;
}

// ============================================================
// SceVideoOut Stubs
// ============================================================

int sceVideoOutOpen(int unk1, int unk2, int unk3, void* unk4) {
    (void)unk1;
    (void)unk2;
    (void)unk3;
    (void)unk4;
    return 0;
}

int sceVideoOutClose(int handle) {
    (void)handle;
    return 0;
}

int sceVideoOutGetResolution(int handle, int* width, int* height) {
    (void)handle;
    if (width) *width = 1920;
    if (height) *height = 1080;
    return 0;
}

int sceVideoOutGetState(int handle, void* state) {
    (void)handle;
    (void)state;
    return 0;
}

int sceVideoOutFlip(int handle, int unk) {
    (void)handle;
    (void)unk;
    return 0;
}

// ============================================================
// SceAppInstUtil Stubs
// ============================================================

int sceAppInstUtilInit(void) {
    return 0;
}

int sceAppInstUtilTerm(void) {
    return 0;
}

int sceAppInstUtilInstallPackage(const char* path, int unk) {
    (void)path;
    (void)unk;
    return 0;
}

int sceAppInstUtilGetProgress(void* progress) {
    (void)progress;
    return 0;
}

// ============================================================
// SceBgft Stubs
// ============================================================

int sceBgftInit(void) {
    return 0;
}

int sceBgftTerm(void) {
    return 0;
}

int sceBgftAddTask(void* task) {
    (void)task;
    return 0;
}

// ============================================================
// SceSysUtil Stubs
// ============================================================

int sceSysUtilInit(void) {
    return 0;
}

int sceSysUtilTerm(void) {
    return 0;
}

// ============================================================
// SceHttp Stubs
// ============================================================

int sceHttpInit(void* unk) {
    (void)unk;
    return 0;
}

int sceHttpTerm(void) {
    return 0;
}

int sceHttpCreateTemplate(const char* name, int unk1, int unk2) {
    (void)name;
    (void)unk1;
    (void)unk2;
    return 0;
}

int sceHttpDestroyTemplate(int template_id) {
    (void)template_id;
    return 0;
}

int sceHttpCreateConnectionWithURL(int template_id, const char* url, int unk) {
    (void)template_id;
    (void)url;
    (void)unk;
    return 0;
}

int sceHttpDeleteConnection(int conn_id) {
    (void)conn_id;
    return 0;
}

int sceHttpCreateRequestWithURL(int conn_id, int method, const char* url, int unk) {
    (void)conn_id;
    (void)method;
    (void)url;
    (void)unk;
    return 0;
}

int sceHttpSetRequestHeader(int request_id, const char* name, const char* value) {
    (void)request_id;
    (void)name;
    (void)value;
    return 0;
}

int sceHttpSendRequest(int request_id, const void* data, int size) {
    (void)request_id;
    (void)data;
    (void)size;
    return 0;
}

int sceHttpGetResponseStatusCode(int request_id) {
    (void)request_id;
    return 200;
}

int sceHttpReadData(int request_id, void* buffer, int size) {
    (void)request_id;
    (void)buffer;
    (void)size;
    return 0;
}

int sceHttpGetResponseContentLength(int request_id) {
    (void)request_id;
    return 0;
}

// ============================================================
// SceSsl Stubs
// ============================================================

int sceSslInit(void) {
    return 0;
}

int sceSslTerm(void) {
    return 0;
}

// ============================================================
// SceSaveData Stubs
// ============================================================

int sceSaveDataInit(const char* title_id) {
    (void)title_id;
    return 0;
}

int sceSaveDataTerm(void) {
    return 0;
}

// ============================================================
// SceShellUIUtil Stubs
// ============================================================

int sceShellUIUtilInit(void) {
    return 0;
}

int sceShellUIUtilTerm(void) {
    return 0;
}

// ============================================================
// SceSysCore Stubs
// ============================================================

int sceSysCoreGetSystemSwVersion(int* version) {
    (void)version;
    return 0;
}

// ============================================================
// POSIX/System call stubs ONLY for functions NOT in toolchain headers
// ============================================================

extern "C" {

// These are NOT provided by the toolchain headers - needed for -nostdlib linking
int mkdir(const char* path, mode_t mode) {
    (void)path;
    (void)mode;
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
    (void)oldpath;
    (void)newpath;
    return 0;
}

char* getcwd(char* buf, size_t size) {
    (void)buf;
    (void)size;
    return NULL;
}

int chdir(const char* path) {
    (void)path;
    return 0;
}

int fchmod(int fd, mode_t mode) {
    (void)fd;
    (void)mode;
    return 0;
}

int chmod(const char* path, mode_t mode) {
    (void)path;
    (void)mode;
    return 0;
}

int ftruncate(int fd, off_t length) {
    (void)fd;
    (void)length;
    return 0;
}

int truncate(const char* path, off_t length) {
    (void)path;
    (void)length;
    return 0;
}

int getrlimit(int resource, struct rlimit* rlim) {
    (void)resource;
    (void)rlim;
    return 0;
}

int cpuset_getaffinity(cpuwhich_t which, id_t id, size_t cpuset_size, cpuset_t* cpuset) {
    (void)which;
    (void)id;
    (void)cpuset_size;
    (void)cpuset;
    return 0;
}

// Missing basic POSIX functions (not in toolchain headers with -nostdlib)
int open(const char* path, int flags, ...) {
    (void)path;
    (void)flags;
    return -1;
}

int close(int fd) {
    (void)fd;
    return 0;
}

ssize_t read(int fd, void* buf, size_t count) {
    (void)fd;
    (void)buf;
    (void)count;
    return -1;
}

ssize_t write(int fd, const void* buf, size_t count) {
    (void)fd;
    (void)buf;
    (void)count;
    return -1;
}

off_t lseek(int fd, off_t offset, int whence) {
    (void)fd;
    (void)offset;
    (void)whence;
    return -1;
}

int fstat(int fd, struct stat* buf) {
    (void)fd;
    (void)buf;
    return -1;
}

int stat(const char* path, struct stat* buf) {
    (void)path;
    (void)buf;
    return -1;
}

int clock_gettime(clockid_t clk_id, struct timespec* tp) {
    (void)clk_id;
    (void)tp;
    return 0;
}

// Missing pthread functions (not in toolchain headers with -nostdlib)
int pthread_create(pthread_t* thread, const pthread_attr_t* attr, void* (*start_routine)(void*), void* arg) {
    (void)thread;
    (void)attr;
    (void)start_routine;
    (void)arg;
    return 0;
}

int pthread_join(pthread_t thread, void** retval) {
    (void)thread;
    (void)retval;
    return 0;
}

int pthread_detach(pthread_t thread) {
    (void)thread;
    return 0;
}

pthread_t pthread_self(void) {
    return (pthread_t)1;
}

int pthread_equal(pthread_t t1, pthread_t t2) {
    (void)t1;
    (void)t2;
    return 0;
}

int pthread_mutex_init(pthread_mutex_t* mutex, const pthread_mutexattr_t* attr) {
    (void)mutex;
    (void)attr;
    return 0;
}

int pthread_mutex_destroy(pthread_mutex_t* mutex) {
    (void)mutex;
    return 0;
}

int pthread_mutex_lock(pthread_mutex_t* mutex) {
    (void)mutex;
    return 0;
}

int pthread_mutex_unlock(pthread_mutex_t* mutex) {
    (void)mutex;
    return 0;
}

int pthread_mutex_trylock(pthread_mutex_t* mutex) {
    (void)mutex;
    return 0;
}

int pthread_cond_init(pthread_cond_t* cond, const pthread_condattr_t* attr) {
    (void)cond;
    (void)attr;
    return 0;
}

int pthread_cond_destroy(pthread_cond_t* cond) {
    (void)cond;
    return 0;
}

int pthread_cond_wait(pthread_cond_t* cond, pthread_mutex_t* mutex) {
    (void)cond;
    (void)mutex;
    return 0;
}

int pthread_cond_signal(pthread_cond_t* cond) {
    (void)cond;
    return 0;
}

int pthread_cond_timedwait(pthread_cond_t* cond, pthread_mutex_t* mutex, const struct timespec* abstime) {
    (void)cond;
    (void)mutex;
    (void)abstime;
    return 0;
}

int pthread_cond_broadcast(pthread_cond_t* cond) {
    (void)cond;
    return 0;
}

int pthread_mutexattr_init(pthread_mutexattr_t* attr) {
    (void)attr;
    return 0;
}

int pthread_mutexattr_destroy(pthread_mutexattr_t* attr) {
    (void)attr;
    return 0;
}

int pthread_mutexattr_settype(pthread_mutexattr_t* attr, int type) {
    (void)attr;
    (void)type;
    return 0;
}

int pthread_once(pthread_once_t* once_control, void (*init_routine)(void)) {
    (void)once_control;
    (void)init_routine;
    return 0;
}

int pthread_key_create(pthread_key_t* key, void (*destructor)(void*)) {
    (void)key;
    (void)destructor;
    return 0;
}

int pthread_key_delete(pthread_key_t key) {
    (void)key;
    return 0;
}

void* pthread_getspecific(pthread_key_t key) {
    (void)key;
    return NULL;
}

int pthread_setspecific(pthread_key_t key, const void* value) {
    (void)key;
    (void)value;
    return 0;
}

int pthread_attr_init(pthread_attr_t* attr) {
    (void)attr;
    return 0;
}

int pthread_attr_destroy(pthread_attr_t* attr) {
    (void)attr;
    return 0;
}

int pthread_attr_setdetachstate(pthread_attr_t* attr, int detachstate) {
    (void)attr;
    (void)detachstate;
    return 0;
}

int pthread_attr_getdetachstate(const pthread_attr_t* attr, int* detachstate) {
    (void)attr;
    (void)detachstate;
    return 0;
}

size_t sceKernelGetDirectMemorySize(void) {
    return 0;
}

int sys_unmount(const char* path, int flags) {
    (void)path;
    (void)flags;
    return 0;
}

int fchown(int fd, uid_t owner, gid_t group) {
    (void)fd;
    (void)owner;
    (void)group;
    return 0;
}

int chown(const char* path, uid_t owner, gid_t group) {
    (void)path;
    (void)owner;
    (void)group;
    return 0;
}

int utimes(const char* path, const struct timeval* times) {
    (void)path;
    (void)times;
    return 0;
}

uid_t getuid(void) {
    return 0;
}

int backtrace(void** buffer, int size) {
    (void)buffer;
    (void)size;
    return 0;
}

// SceKernel debugging/backtrace
int sceKernelBacktraceSelf(callframe_t frames[], size_t numBytesBuffer, uint32_t* pNumReturn, int mode) {
    (void)frames;
    (void)numBytesBuffer;
    (void)pNumReturn;
    (void)mode;
    return 0;
}

int32_t sceKernelVirtualQuery(const void* addr, int flags, OrbisKernelVirtualQueryInfo* info, size_t infoSize) {
    (void)addr;
    (void)flags;
    (void)info;
    (void)infoSize;
    return 0;
}

// SceUserService
int sceUserServiceGetForegroundUser(uint32_t* userId) {
    if (userId) *userId = 0;
    return 0;
}

int sceUserServiceGetRegisteredUserIdList(OrbisUserServiceRegisteredUserIdList* userIdList) {
    (void)userIdList;
    return 0;
}

// SceLncUtil
int sceLncUtilGetAppId(const char* TID) {
    (void)TID;
    return 0;
}

uint32_t sceLncUtilLaunchApp(const char* tid, const char* argv[], LncAppParam* param) {
    (void)tid;
    (void)argv;
    (void)param;
    return 0;
}

int sceLncUtilGetAppTitleId(int appid, char* tid_out) {
    (void)appid;
    (void)tid_out;
    return 0;
}

// SceAppInstUtil
int sceAppInstUtilAppGetInsertedDiscTitleId(const char* tid) {
    (void)tid;
    return 0;
}

int sceAppInstUtilTerminate(void) {
    return 0;
}

int sceAppInstUtilAppExists(const char* tid, int* flag) {
    (void)tid;
    (void)flag;
    return 0;
}

// SceSysUtil
int sceSysUtilSendSystemNotificationWithText(int messageType, const char* message) {
    (void)messageType;
    (void)message;
    return 0;
}

// System params
int32_t sceSystemServiceParamGetInt(int32_t paramId, int32_t* value) {
    (void)paramId;
    (void)value;
    return 0;
}

// SceKernel event flags
int sceKernelOpenEventFlag(void* event, const char* name) {
    (void)event;
    (void)name;
    return 0;
}

int sceKernelCloseEventFlag(void* event) {
    (void)event;
    return 0;
}

int sceKernelPollEventFlag(void* ef, uint64_t bitPattern, uint32_t waitMode, uint64_t* pResultPat) {
    (void)ef;
    (void)bitPattern;
    (void)waitMode;
    (void)pResultPat;
    return 0;
}

// SceKernel directory reading
int sceKernelGetdents(int fd, char* buf, int nbytes) {
    (void)fd;
    (void)buf;
    (void)nbytes;
    return 0;
}

// SceKernel time
uint64_t sceKernelReadTsc(void) {
    return 0;
}

uint64_t sceKernelGetProcessTime(void) {
    return 0;
}

uint64_t sceKernelGetTscFrequency(void) {
    return 1000000;
}

// SceUserService
int sceUserServiceGetUserName(int user_id, char* name, size_t size) {
    (void)user_id;
    (void)name;
    (void)size;
    return 0;
}

// SceSystemService
int sceSystemServiceLaunchApp(const char* titleId, const char* argv[], LncAppParam* param) {
    (void)titleId;
    (void)argv;
    (void)param;
    return 0;
}

// SceShellCoreUtil
int sceShellCoreUtilRequestEjectDevice(const char* devnode) {
    (void)devnode;
    return 0;
}

// ScePad (from libScePad.h)
int scePadGetHandle(int uid, int idc, int idc_1) {
    (void)uid;
    (void)idc;
    (void)idc_1;
    return 0;
}

// SceSystemService (from utils.h extern "C")
int sceSystemServiceGetAppIdOfBigApp(void) {
    return 0;
}

int sceSystemServiceKillApp(uint32_t appid, int opt, int method, int reason) {
    (void)appid;
    (void)opt;
    (void)method;
    (void)reason;
    return 0;
}

int sceSystemServiceGetAppIdOfMiniApp(void) {
    return 0;
}

int sceSystemServiceLoadExec(const char* eboot, const char* argv[]) {
    (void)eboot;
    (void)argv;
    return 0;
}

int64_t sceKernelSendNotificationRequest(int64_t unk1, const char* Buffer, size_t size, int64_t unk2) {
    (void)unk1;
    (void)Buffer;
    (void)size;
    (void)unk2;
    return 0;
}

int pthread_rwlock_init(pthread_rwlock_t* rwlock, const pthread_rwlockattr_t* attr) {
    (void)rwlock;
    (void)attr;
    return 0;
}

int pthread_rwlock_destroy(pthread_rwlock_t* rwlock) {
    (void)rwlock;
    return 0;
}

int pthread_rwlock_rdlock(pthread_rwlock_t* rwlock) {
    (void)rwlock;
    return 0;
}

int pthread_rwlock_wrlock(pthread_rwlock_t* rwlock) {
    (void)rwlock;
    return 0;
}

int pthread_rwlock_unlock(pthread_rwlock_t* rwlock) {
    (void)rwlock;
    return 0;
}

// Missing syscalls for -nostdlib
int sched_yield(void) {
    return 0;
}

void* mmap(void* addr, size_t length, int prot, int flags, int fd, off_t offset) {
    (void)addr;
    (void)length;
    (void)prot;
    (void)flags;
    (void)fd;
    (void)offset;
    return MAP_FAILED;
}

int munmap(void* addr, size_t length) {
    (void)addr;
    (void)length;
    return 0;
}

// Additional POSIX functions needed by toolchain libc
ssize_t _readv(int fd, const struct iovec* iov, int iovcnt) {
    (void)fd;
    (void)iov;
    (void)iovcnt;
    return -1;
}

ssize_t _writev(int fd, const struct iovec* iov, int iovcnt) {
    (void)fd;
    (void)iov;
    (void)iovcnt;
    return -1;
}

ssize_t _write(int fd, const void* buf, size_t count) {
    (void)fd;
    (void)buf;
    (void)count;
    return -1;
}

int _nanosleep(const struct timespec* req, struct timespec* rem) {
    (void)req;
    (void)rem;
    return 0;
}

// getdents - directory reading (used by readdir)
// Must match toolchain dirent.h signature: int getdents(int, struct dirent *, size_t)
int getdents(int fd, struct dirent* buf, size_t nbytes) {
    (void)fd;
    (void)buf;
    (void)nbytes;
    return 0;
}

// PS4 SDK functions (need C linkage because toolchain headers declare them with extern "C")
int sceKernelLoadStartModule(const char* path, int flags, void* argp, int argp_size, int* modid, int* ret) {
    (void)path;
    (void)flags;
    (void)argp;
    (void)argp_size;
    (void)modid;
    (void)ret;
    return 0;
}

// orbisAudio / sceAudioOut functions (matching orbisAudio.h signatures, C linkage)
int orbisAudioInit(void) {
    return 0;
}

void orbisAudioFinish(void) {
}

int orbisAudioInitChannel(int channel, int bufferSize, int sampleRate, int format) {
    (void)channel;
    (void)bufferSize;
    (void)sampleRate;
    (void)format;
    return 0;
}

int orbisAudioReleaseChannel(int channel) {
    (void)channel;
    return 0;
}

int orbisAudioGetHandle(int channel) {
    (void)channel;
    return 0;
}

// Callback function type: void callback(OrbisAudioSample* buffer, unsigned int length, void* userdata)
typedef void (*OrbisAudioCallback)(int16_t* buffer, unsigned int length, void* userdata);

int orbisAudioSetCallback(int channel, OrbisAudioCallback callback, void* userdata) {
    (void)channel;
    (void)callback;
    (void)userdata;
    return 0;
}

int orbisAudioRemoveCallback(int channel) {
    (void)channel;
    return 0;
}

int orbisAudioPause(int channel) {
    (void)channel;
    return 0;
}

int orbisAudioResume(int channel) {
    (void)channel;
    return 0;
}

int orbisAudioWrite(int channel, const void* buffer, size_t size) {
    (void)channel;
    (void)buffer;
    (void)size;
    return 0;
}

int orbisAudioGetBuffered(int channel) {
    (void)channel;
    return 0;
}

int orbisAudioGetFree(int channel) {
    (void)channel;
    return 0;
}

// sceAudioOutOutput - matches orbisAudio.h signature
int sceAudioOutOutput(int handle, void* buffer) {
    (void)handle;
    (void)buffer;
    return 0;
}

// getpid - standard POSIX function
pid_t getpid(void) {
    return 1;
}

// ============================================================
// Missing C library functions (referenced by toolchain libc.a)
// ============================================================

void _exit(int status) {
    (void)status;
    while (1) {}
}

void _Exit(int status) {
    (void)status;
    while (1) {}
}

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

// ============================================================
// PS4 SDK functions (referenced by utils.cpp, itemzcore_init.cpp)
// ============================================================
// These need C linkage because defines.h includes system headers (libSceSysmodule.h)
// that declare these with extern "C"

// ============================================================
// Dialog functions (referenced by utils.cpp)
// ============================================================

void OrbisMsgDialogParamInitialize(OrbisMsgDialogParam* param) {
    (void)param;
}

int sceMsgDialogProgressBarSetValue(int target, int value) {
    (void)target;
    (void)value;
    return 0;
}

int sceMsgDialogProgressBarSetMsg(int target, const char* msg) {
    (void)target;
    (void)msg;
    return 0;
}

// ============================================================
// SQLite functions (referenced by sql.cpp)
// ============================================================

int sqlite3_open_v2(const char* filename, void** ppDb, int flags, const char* zVfs) {
    (void)filename;
    (void)ppDb;
    (void)flags;
    (void)zVfs;
    return 0;
}

const char* sqlite3_errmsg(void* db) {
    (void)db;
    return "SQLite not implemented";
}

int sqlite3_close(void* db) {
    (void)db;
    return 0;
}

int sqlite3_prepare_v2(void* db, const char* zSql, int nByte, void** ppStmt, const char** pzTail) {
    (void)db;
    (void)zSql;
    (void)nByte;
    (void)ppStmt;
    (void)pzTail;
    return 0;
}

int sqlite3_step(void* stmt) {
    (void)stmt;
    return 101; // SQLITE_DONE
}

int sqlite3_column_count(void* stmt) {
    (void)stmt;
    return 0;
}

const char* sqlite3_column_name(void* stmt, int iCol) {
    (void)stmt;
    (void)iCol;
    return NULL;
}

int sqlite3_column_type(void* stmt, int iCol) {
    (void)stmt;
    (void)iCol;
    return 0;
}

const unsigned char* sqlite3_column_text(void* stmt, int iCol) {
    (void)stmt;
    (void)iCol;
    return NULL;
}

int sqlite3_column_int(void* stmt, int iCol) {
    (void)stmt;
    (void)iCol;
    return 0;
}

int64_t sqlite3_column_int64(void* stmt, int iCol) {
    (void)stmt;
    (void)iCol;
    return 0;
}

double sqlite3_column_double(void* stmt, int iCol) {
    (void)stmt;
    (void)iCol;
    return 0.0;
}

const void* sqlite3_column_blob(void* stmt, int iCol) {
    (void)stmt;
    (void)iCol;
    return NULL;
}

int sqlite3_column_bytes(void* stmt, int iCol) {
    (void)stmt;
    (void)iCol;
    return 0;
}

int sqlite3_finalize(void* stmt) {
    (void)stmt;
    return 0;
}

int sqlite3_exec(void* db, const char* sql, int (*callback)(void*,int,char**,char**), void* arg, char** errmsg) {
    (void)db;
    (void)sql;
    (void)callback;
    (void)arg;
    (void)errmsg;
    return 0;
}

const char* sqlite3_libversion(void) {
    return "3.0.0-stub";
}

int sqlite3_libversion_number(void) {
    return 3000000;
}

} // extern "C" for POSIX/PS4 SDK C-linkage functions

// ============================================================
// C++ linkage functions (not in extern "C" in headers)
// ============================================================

// query_dlc_database - declared in utils.h:703 WITHOUT extern "C" (C++ linkage)
std::vector<std::tuple<std::string, std::string, std::string>> query_dlc_database(const std::string& title_id) {
    (void)title_id;
    return {};
}

// Exception handling frame symbols (required by libc++ unwinder)
extern "C" {
    void* __eh_frame_start = NULL;
    void* __eh_frame_end = NULL;
    void* __eh_frame_hdr_start = NULL;
    void* __eh_frame_hdr_end = NULL;
}

// ============================================================
// Functions from utils.cpp extern "C" block (forward declarations)
// These have C linkage but are only used internally
// ============================================================

extern "C" {

int sceShellUIUtilInitialize(void) {
    return 0;
}

int sceShellUIUtilLaunchByUri(const char* uri, SceShellUIUtilLaunchByUriParam* Param) {
    (void)uri;
    (void)Param;
    return 0;
}

int sceAppInstUtilAppUnInstallAddcont(const char* title_id, const char* content_id) {
    (void)title_id;
    (void)content_id;
    return 0;
}

int sceAppInstUtilAppUnInstallPat(const char* tid) {
    (void)tid;
    return 0;
}

int malloc_stats_fast(LibcMallocManagedSize* ManagedSize) {
    (void)ManagedSize;
    return 0;
}

// Functions from installpkg.h extern "C" block
int sceAppInstUtilInitialize(void) {
    return 0;
}

int sceAppInstUtilAppUnInstall(const char* title_id) {
    (void)title_id;
    return 0;
}

int sceAppInstUtilAppGetSize(const char* title_id, uint64_t* buf) {
    (void)title_id;
    if (buf) *buf = 0;
    return 0;
}

int sceBgftServiceInit(struct bgft_init_params* params) {
    (void)params;
    return 0;
}

int sceBgftServiceTerm(void) {
    return 0;
}

// Functions from net.h extern "C" block
int sceNetCtlInit(void) {
    return 0;
}

int sceNetCtlGetInfo(int info_id, void* info) {
    (void)info_id;
    (void)info;
    return 0;
}

// Functions from log.cpp / other sources
int sceKernelDebugOutText(int DBG_CHANNEL, const char* text) {
    (void)DBG_CHANNEL;
    (void)text;
    return 0;
}

// Custom functions used in codebase (C linkage)
void loadModulesVanilla(void) {
}

// pthread_getthreadid_np - declared as extern "C" int in sig_handler.cpp:170
// Toolchain headers may declare it as returning long
long pthread_getthreadid_np(void) {
    return 1;
}

// Dumper function (declared in defines.h with extern "C")
int Dumper(Dumper_Options* options) {
    (void)options;
    return 0;
}

} // extern "C" for internal forward declarations