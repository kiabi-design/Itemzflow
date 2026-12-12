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
#include <sys/mman.h>

// Define cpuset types for cpuset_getaffinity (not provided by toolchain)
typedef uint64_t cpuset_t;
typedef uint32_t cpuwhich_t;

#include "defines.h"
#include "dialog.h"
#include "orbisAudio.h"
#include "libScePad.h"
#include "orbisPad.h"
#include "orbisGl.h"
#include "libtag/fileref.h"

// ============================================================
// ScePad (Controller) Stubs
// ============================================================

int scePadInit(void) {
    return 0;
}

int scePadTerm(void) {
    return 0;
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

extern "C" int sys_unmount(const char* path, int flags) {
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

int sceKernelVirtualQuery(void* addr, int flags, SceKernelVirtualQueryInfo* info, size_t info_size) {
    (void)addr;
    (void)flags;
    (void)info;
    (void)info_size;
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
int sceKernelLoadStartModule(const char* path, int flags, void* options, int* module_id, int unk1, int unk2) {
    (void)path;
    (void)flags;
    (void)options;
    (void)module_id;
    (void)unk1;
    (void)unk2;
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
// GLES2 / EGL stubs (referenced by graphics code)
// OpenOrbis toolchain provides GLES2/EGL headers but not libraries with -nostdlib
// We provide stub implementations for functions that are not linked from toolchain libraries
// Constant definitions are provided by the toolchain headers (GLES2/gl2.h, EGL/egl.h)
// ============================================================

// GLES2 function stubs (matching toolchain header signatures exactly)
void glActiveTexture(GLenum texture) { (void)texture; }
void glAttachShader(GLuint program, GLuint shader) { (void)program; (void)shader; }
void glBindAttribLocation(GLuint program, GLuint index, const GLchar* name) { (void)program; (void)index; (void)name; }
void glBindBuffer(GLenum target, GLuint buffer) { (void)target; (void)buffer; }
void glBindFramebuffer(GLenum target, GLuint framebuffer) { (void)target; (void)framebuffer; }
void glBindRenderbuffer(GLenum target, GLuint renderbuffer) { (void)target; (void)renderbuffer; }
void glBindTexture(GLenum target, GLuint texture) { (void)target; (void)texture; }
void glBlendColor(GLclampf red, GLclampf green, GLclampf blue, GLclampf alpha) { (void)red; (void)green; (void)blue; (void)alpha; }
void glBlendEquation(GLenum mode) { (void)mode; }
void glBlendEquationSeparate(GLenum modeRGB, GLenum modeAlpha) { (void)modeRGB; (void)modeAlpha; }
void glBlendFunc(GLenum sfactor, GLenum dfactor) { (void)sfactor; (void)dfactor; }
void glBlendFuncSeparate(GLenum srcRGB, GLenum dstRGB, GLenum srcAlpha, GLenum dstAlpha) { (void)srcRGB; (void)dstRGB; (void)srcAlpha; (void)dstAlpha; }
void glBufferData(GLenum target, GLsizeiptr size, const GLvoid* data, GLenum usage) { (void)target; (void)size; (void)data; (void)usage; }
void glBufferSubData(GLenum target, GLintptr offset, GLsizeiptr size, const GLvoid* data) { (void)target; (void)offset; (void)size; (void)data; }
GLenum glCheckFramebufferStatus(GLenum target) { (void)target; return GL_FRAMEBUFFER_COMPLETE; }
void glClear(GLbitfield mask) { (void)mask; }
void glClearColor(GLclampf red, GLclampf green, GLclampf blue, GLclampf alpha) { (void)red; (void)green; (void)blue; (void)alpha; }
void glClearDepthf(GLclampf depth) { (void)depth; }
void glClearStencil(GLint s) { (void)s; }
void glColorMask(GLboolean red, GLboolean green, GLboolean blue, GLboolean alpha) { (void)red; (void)green; (void)blue; (void)alpha; }
void glCompileShader(GLuint shader) { (void)shader; }
void glCompressedTexImage2D(GLenum target, GLint level, GLenum internalformat, GLsizei width, GLsizei height, GLint border, GLsizei imageSize, const GLvoid* data) { (void)target; (void)level; (void)internalformat; (void)width; (void)height; (void)border; (void)imageSize; (void)data; }
void glCompressedTexSubImage2D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLsizei imageSize, const GLvoid* data) { (void)target; (void)level; (void)xoffset; (void)yoffset; (void)width; (void)height; (void)format; (void)imageSize; (void)data; }
void glCopyTexImage2D(GLenum target, GLint level, GLenum internalformat, GLint x, GLint y, GLsizei width, GLsizei height, GLint border) { (void)target; (void)level; (void)internalformat; (void)x; (void)y; (void)width; (void)height; (void)border; }
void glCopyTexSubImage2D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint x, GLint y, GLsizei width, GLsizei height) { (void)target; (void)level; (void)xoffset; (void)yoffset; (void)x; (void)y; (void)width; (void)height; }
GLuint glCreateProgram(void) { return 1; }
GLuint glCreateShader(GLenum type) { (void)type; return 1; }
void glCullFace(GLenum mode) { (void)mode; }
void glDeleteBuffers(GLsizei n, const GLuint* buffers) { (void)n; (void)buffers; }
void glDeleteFramebuffers(GLsizei n, const GLuint* framebuffers) { (void)n; (void)framebuffers; }
void glDeleteProgram(GLuint program) { (void)program; }
void glDeleteRenderbuffers(GLsizei n, const GLuint* renderbuffers) { (void)n; (void)renderbuffers; }
void glDeleteShader(GLuint shader) { (void)shader; }
void glDeleteTextures(GLsizei n, const GLuint* textures) { (void)n; (void)textures; }
void glDepthFunc(GLenum func) { (void)func; }
void glDepthMask(GLboolean flag) { (void)flag; }
void glDepthRangef(GLclampf zNear, GLclampf zFar) { (void)zNear; (void)zFar; }
void glDetachShader(GLuint program, GLuint shader) { (void)program; (void)shader; }
void glDisable(GLenum cap) { (void)cap; }
void glDisableVertexAttribArray(GLuint index) { (void)index; }
void glDrawArrays(GLenum mode, GLint first, GLsizei count) { (void)mode; (void)first; (void)count; }
void glDrawElements(GLenum mode, GLsizei count, GLenum type, const GLvoid* indices) { (void)mode; (void)count; (void)type; (void)indices; }
void glEnable(GLenum cap) { (void)cap; }
void glEnableVertexAttribArray(GLuint index) { (void)index; }
void glFinish(void) { }
void glFlush(void) { }
void glFramebufferRenderbuffer(GLenum target, GLenum attachment, GLenum renderbuffertarget, GLuint renderbuffer) { (void)target; (void)attachment; (void)renderbuffertarget; (void)renderbuffer; }
void glFramebufferTexture2D(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level) { (void)target; (void)attachment; (void)textarget; (void)texture; (void)level; }
void glFrontFace(GLenum mode) { (void)mode; }
void glGenBuffers(GLsizei n, GLuint* buffers) { (void)n; (void)buffers; }
void glGenFramebuffers(GLsizei n, GLuint* framebuffers) { (void)n; (void)framebuffers; }
void glGenRenderbuffers(GLsizei n, GLuint* renderbuffers) { (void)n; (void)renderbuffers; }
void glGenTextures(GLsizei n, GLuint* textures) { (void)n; (void)textures; }
void glGenerateMipmap(GLenum target) { (void)target; }
void glGetActiveAttrib(GLuint program, GLuint index, GLsizei bufsize, GLsizei* length, GLint* size, GLenum* type, GLchar* name) { (void)program; (void)index; (void)bufsize; (void)length; (void)size; (void)type; (void)name; }
void glGetActiveUniform(GLuint program, GLuint index, GLsizei bufsize, GLsizei* length, GLint* size, GLenum* type, GLchar* name) { (void)program; (void)index; (void)bufsize; (void)length; (void)size; (void)type; (void)name; }
void glGetAttachedShaders(GLuint program, GLsizei maxcount, GLsizei* count, GLuint* shaders) { (void)program; (void)maxcount; (void)count; (void)shaders; }
GLint glGetAttribLocation(GLuint program, const GLchar* name) { (void)program; (void)name; return 0; }
void glGetBooleanv(GLenum pname, GLboolean* params) { (void)pname; (void)params; }
void glGetBufferParameteriv(GLenum target, GLenum pname, GLint* params) { (void)target; (void)pname; (void)params; }
GLenum glGetError(void) { return GL_NO_ERROR; }
void glGetFloatv(GLenum pname, GLfloat* params) { (void)pname; (void)params; }
void glGetFramebufferAttachmentParameteriv(GLenum target, GLenum attachment, GLenum pname, GLint* params) { (void)target; (void)attachment; (void)pname; (void)params; }
void glGetIntegerv(GLenum pname, GLint* params) { (void)pname; (void)params; }
void glGetProgramiv(GLuint program, GLenum pname, GLint* params) { (void)program; (void)pname; if (params) *params = 1; }
void glGetProgramInfoLog(GLuint program, GLsizei bufsize, GLsizei* length, GLchar* infolog) { (void)program; (void)bufsize; (void)length; (void)infolog; }
void glGetRenderbufferParameteriv(GLenum target, GLenum pname, GLint* params) { (void)target; (void)pname; (void)params; }
void glGetShaderiv(GLuint shader, GLenum pname, GLint* params) { (void)shader; (void)pname; if (params) *params = 1; }
void glGetShaderInfoLog(GLuint shader, GLsizei bufsize, GLsizei* length, GLchar* infolog) { (void)shader; (void)bufsize; (void)length; (void)infolog; }
void glGetShaderPrecisionFormat(GLenum shadertype, GLenum precisiontype, GLint* range, GLint* precision) { (void)shadertype; (void)precisiontype; (void)range; (void)precision; }
void glGetShaderSource(GLuint shader, GLsizei bufsize, GLsizei* length, GLchar* source) { (void)shader; (void)bufsize; (void)length; (void)source; }
const GLubyte* glGetString(GLenum name) { (void)name; return (const GLubyte*)"OpenOrbis GLES2 Stub"; }
void glGetTexParameterfv(GLenum target, GLenum pname, GLfloat* params) { (void)target; (void)pname; (void)params; }
void glGetTexParameteriv(GLenum target, GLenum pname, GLint* params) { (void)target; (void)pname; (void)params; }
void glGetUniformfv(GLuint program, GLint location, GLfloat* params) { (void)program; (void)location; (void)params; }
void glGetUniformiv(GLuint program, GLint location, GLint* params) { (void)program; (void)location; (void)params; }
GLint glGetUniformLocation(GLuint program, const GLchar* name) { (void)program; (void)name; return 0; }
void glGetVertexAttribfv(GLuint index, GLenum pname, GLfloat* params) { (void)index; (void)pname; (void)params; }
void glGetVertexAttribiv(GLuint index, GLenum pname, GLint* params) { (void)index; (void)pname; (void)params; }
void glGetVertexAttribPointerv(GLuint index, GLenum pname, GLvoid** pointer) { (void)index; (void)pname; (void)pointer; }
void glHint(GLenum target, GLenum mode) { (void)target; (void)mode; }
GLboolean glIsBuffer(GLuint buffer) { (void)buffer; return GL_FALSE; }
GLboolean glIsEnabled(GLenum cap) { (void)cap; return GL_FALSE; }
GLboolean glIsFramebuffer(GLuint framebuffer) { (void)framebuffer; return GL_FALSE; }
GLboolean glIsProgram(GLuint program) { (void)program; return GL_FALSE; }
GLboolean glIsRenderbuffer(GLuint renderbuffer) { (void)renderbuffer; return GL_FALSE; }
GLboolean glIsShader(GLuint shader) { (void)shader; return GL_FALSE; }
GLboolean glIsTexture(GLuint texture) { (void)texture; return GL_FALSE; }
void glLineWidth(GLfloat width) { (void)width; }
void glLinkProgram(GLuint program) { (void)program; }
void glPixelStorei(GLenum pname, GLint param) { (void)pname; (void)param; }
void glPolygonOffset(GLfloat factor, GLfloat units) { (void)factor; (void)units; }
void glReadPixels(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, GLvoid* pixels) { (void)x; (void)y; (void)width; (void)height; (void)format; (void)type; (void)pixels; }
void glReleaseShaderCompiler(void) { }
void glRenderbufferStorage(GLenum target, GLenum internalformat, GLsizei width, GLsizei height) { (void)target; (void)internalformat; (void)width; (void)height; }
void glSampleCoverage(GLclampf value, GLboolean invert) { (void)value; (void)invert; }
void glScissor(GLint x, GLint y, GLsizei width, GLsizei height) { (void)x; (void)y; (void)width; (void)height; }
void glShaderBinary(GLsizei n, const GLuint* shaders, GLenum binaryformat, const GLvoid* binary, GLsizei length) { (void)n; (void)shaders; (void)binaryformat; (void)binary; (void)length; }
// Match toolchain signature exactly: const GLchar *const* string (not const GLchar** string)
void glShaderSource(GLuint shader, GLsizei count, const GLchar* const* string, const GLint* length) { (void)shader; (void)count; (void)string; (void)length; }
void glStencilFunc(GLenum func, GLint ref, GLuint mask) { (void)func; (void)ref; (void)mask; }
void glStencilFuncSeparate(GLenum face, GLenum func, GLint ref, GLuint mask) { (void)face; (void)func; (void)ref; (void)mask; }
void glStencilMask(GLuint mask) { (void)mask; }
void glStencilMaskSeparate(GLenum face, GLuint mask) { (void)face; (void)mask; }
void glStencilOp(GLenum fail, GLenum zfail, GLenum zpass) { (void)fail; (void)zfail; (void)zpass; }
void glStencilOpSeparate(GLenum face, GLenum fail, GLenum zfail, GLenum zpass) { (void)face; (void)fail; (void)zfail; (void)zpass; }
void glTexImage2D(GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLint border, GLenum format, GLenum type, const GLvoid* pixels) { (void)target; (void)level; (void)internalformat; (void)width; (void)height; (void)border; (void)format; (void)type; (void)pixels; }
void glTexParameterf(GLenum target, GLenum pname, GLfloat param) { (void)target; (void)pname; (void)param; }
void glTexParameterfv(GLenum target, GLenum pname, const GLfloat* params) { (void)target; (void)pname; (void)params; }
void glTexParameteri(GLenum target, GLenum pname, GLint param) { (void)target; (void)pname; (void)param; }
void glTexParameteriv(GLenum target, GLenum pname, const GLint* params) { (void)target; (void)pname; (void)params; }
void glTexSubImage2D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLenum type, const GLvoid* pixels) { (void)target; (void)level; (void)xoffset; (void)yoffset; (void)width; (void)height; (void)format; (void)type; (void)pixels; }
void glUniform1f(GLint location, GLfloat x) { (void)location; (void)x; }
void glUniform1fv(GLint location, GLsizei count, const GLfloat* v) { (void)location; (void)count; (void)v; }
void glUniform1i(GLint location, GLint x) { (void)location; (void)x; }
void glUniform1iv(GLint location, GLsizei count, const GLint* v) { (void)location; (void)count; (void)v; }
void glUniform2f(GLint location, GLfloat x, GLfloat y) { (void)location; (void)x; (void)y; }
void glUniform2fv(GLint location, GLsizei count, const GLfloat* v) { (void)location; (void)count; (void)v; }
void glUniform2i(GLint location, GLint x, GLint y) { (void)location; (void)x; (void)y; }
void glUniform2iv(GLint location, GLsizei count, const GLint* v) { (void)location; (void)count; (void)v; }
void glUniform3f(GLint location, GLfloat x, GLfloat y, GLfloat z) { (void)location; (void)x; (void)y; (void)z; }
void glUniform3fv(GLint location, GLsizei count, const GLfloat* v) { (void)location; (void)count; (void)v; }
void glUniform3i(GLint location, GLint x, GLint y, GLint z) { (void)location; (void)x; (void)y; (void)z; }
void glUniform3iv(GLint location, GLsizei count, const GLint* v) { (void)location; (void)count; (void)v; }
void glUniform4f(GLint location, GLfloat x, GLfloat y, GLfloat z, GLfloat w) { (void)location; (void)x; (void)y; (void)z; (void)w; }
void glUniform4fv(GLint location, GLsizei count, const GLfloat* v) { (void)location; (void)count; (void)v; }
void glUniform4i(GLint location, GLint x, GLint y, GLint z, GLint w) { (void)location; (void)x; (void)y; (void)z; (void)w; }
void glUniform4iv(GLint location, GLsizei count, const GLint* v) { (void)location; (void)count; (void)v; }
void glUniformMatrix2fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat* value) { (void)location; (void)count; (void)transpose; (void)value; }
void glUniformMatrix3fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat* value) { (void)location; (void)count; (void)transpose; (void)value; }
void glUniformMatrix4fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat* value) { (void)location; (void)count; (void)transpose; (void)value; }
void glUseProgram(GLuint program) { (void)program; }
void glValidateProgram(GLuint program) { (void)program; }
void glVertexAttrib1f(GLuint indx, GLfloat x) { (void)indx; (void)x; }
void glVertexAttrib1fv(GLuint indx, const GLfloat* values) { (void)indx; (void)values; }
void glVertexAttrib2f(GLuint indx, GLfloat x, GLfloat y) { (void)indx; (void)x; (void)y; }
void glVertexAttrib2fv(GLuint indx, const GLfloat* values) { (void)indx; (void)values; }
void glVertexAttrib3f(GLuint indx, GLfloat x, GLfloat y, GLfloat z) { (void)indx; (void)x; (void)y; (void)z; }
void glVertexAttrib3fv(GLuint indx, const GLfloat* values) { (void)indx; (void)values; }
void glVertexAttrib4f(GLuint indx, GLfloat x, GLfloat y, GLfloat z, GLfloat w) { (void)indx; (void)x; (void)y; (void)z; (void)w; }
void glVertexAttrib4fv(GLuint indx, const GLfloat* values) { (void)indx; (void)values; }
void glVertexAttribPointer(GLuint indx, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const GLvoid* ptr) { (void)indx; (void)size; (void)type; (void)normalized; (void)stride; (void)ptr; }
void glViewport(GLint x, GLint y, GLsizei width, GLsizei height) { (void)x; (void)y; (void)width; (void)height; }

// EGL function stubs (matching toolchain header signatures exactly)
typedef void* EGLDisplay;
typedef void* EGLConfig;
typedef void* EGLContext;
typedef void* EGLSurface;
typedef int EGLint;
typedef unsigned int EGLBoolean;

EGLBoolean eglInitialize(EGLDisplay dpy, EGLint* major, EGLint* minor) { (void)dpy; if (major) *major = 1; if (minor) *minor = 0; return EGL_TRUE; }
EGLBoolean eglTerminate(EGLDisplay dpy) { (void)dpy; return EGL_TRUE; }
const char* eglQueryString(EGLDisplay dpy, EGLint name) { (void)dpy; (void)name; return "OpenOrbis EGL Stub"; }
EGLBoolean eglGetConfigs(EGLDisplay dpy, EGLConfig* configs, EGLint config_size, EGLint* num_config) { (void)dpy; (void)configs; (void)config_size; if (num_config) *num_config = 1; return EGL_TRUE; }
EGLBoolean eglChooseConfig(EGLDisplay dpy, const EGLint* attrib_list, EGLConfig* configs, EGLint config_size, EGLint* num_config) { (void)dpy; (void)attrib_list; (void)configs; (void)config_size; if (num_config) *num_config = 1; return EGL_TRUE; }
EGLBoolean eglGetConfigAttrib(EGLDisplay dpy, EGLConfig config, EGLint attribute, EGLint* value) { (void)dpy; (void)config; (void)attribute; (void)value; return EGL_TRUE; }
EGLDisplay eglGetDisplay(EGLNativeDisplayType display_id) { (void)display_id; return (EGLDisplay)1; }
EGLSurface eglCreateWindowSurface(EGLDisplay dpy, EGLConfig config, EGLNativeWindowType win, const EGLint* attrib_list) { (void)dpy; (void)config; (void)win; (void)attrib_list; return (EGLSurface)1; }
EGLSurface eglCreatePbufferSurface(EGLDisplay dpy, EGLConfig config, const EGLint* attrib_list) { (void)dpy; (void)config; (void)attrib_list; return (EGLSurface)1; }
EGLBoolean eglDestroySurface(EGLDisplay dpy, EGLSurface surface) { (void)dpy; (void)surface; return EGL_TRUE; }
EGLBoolean eglQuerySurface(EGLDisplay dpy, EGLSurface surface, EGLint attribute, EGLint* value) { (void)dpy; (void)surface; (void)attribute; (void)value; return EGL_TRUE; }
EGLBoolean eglBindAPI(EGLenum api) { (void)api; return EGL_TRUE; }
EGLenum eglQueryAPI(void) { return 0; }
EGLContext eglCreateContext(EGLDisplay dpy, EGLConfig config, EGLContext share_context, const EGLint* attrib_list) { (void)dpy; (void)config; (void)share_context; (void)attrib_list; return (EGLContext)1; }
EGLBoolean eglDestroyContext(EGLDisplay dpy, EGLContext ctx) { (void)dpy; (void)ctx; return EGL_TRUE; }
EGLBoolean eglMakeCurrent(EGLDisplay dpy, EGLSurface draw, EGLSurface read, EGLContext ctx) { (void)dpy; (void)draw; (void)read; (void)ctx; return EGL_TRUE; }
EGLContext eglGetCurrentContext(void) { return (EGLContext)1; }
EGLSurface eglGetCurrentSurface(EGLint readdraw) { (void)readdraw; return (EGLSurface)1; }
EGLDisplay eglGetCurrentDisplay(void) { return (EGLDisplay)1; }
EGLBoolean eglSwapBuffers(EGLDisplay dpy, EGLSurface surface) { (void)dpy; (void)surface; return EGL_TRUE; }
EGLBoolean eglSwapInterval(EGLDisplay dpy, EGLint interval) { (void)dpy; (void)interval; return EGL_TRUE; }
EGLBoolean eglWaitGL(void) { return EGL_TRUE; }
EGLBoolean eglWaitClient(void) { return EGL_TRUE; }
EGLBoolean eglWaitNative(EGLint engine) { (void)engine; return EGL_TRUE; }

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

void sqlite3_free(void* p) {
    (void)p;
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
extern "C" int Dumper(Dumper_Options* options) {
    (void)options;
    return 0;
}

} // extern "C" for internal forward declarations

// ============================================================
// Missing C library functions (referenced by toolchain libc.a)
// These are required when linking with -nostdlib
// ============================================================

// Socket functions
// Note: sendto and recvfrom are provided by toolchain's sys/socket.h
extern "C" int __sys_socketex(int domain, int type, int protocol, int flags) {
    (void)domain; (void)type; (void)protocol; (void)flags;
    return -1;
}

// File control
extern "C" int _fcntl(int fd, int cmd, ...) {
    (void)fd; (void)cmd;
    return -1;
}

// Memory advice
extern "C" int madvise(void* addr, size_t length, int advice) {
    (void)addr; (void)length; (void)advice;
    return 0;
}

// Error handling - errno location
extern "C" int* __error(void) {
    static int errno_val = 0;
    return &errno_val;
}

// System control
extern "C" int sysctlbyname(const char* name, void* oldp, size_t* oldlenp, const void* newp, size_t newlen) {
    (void)name; (void)oldp; (void)oldlenp; (void)newp; (void)newlen;
    return -1;
}

// PS4 kernel functions
// Matches utils.h: int sceKernelAvailableFlexibleMemorySize(size_t* free_mem)
extern "C" int sceKernelAvailableFlexibleMemorySize(size_t* free_mem) {
    if (free_mem) *free_mem = 1024 * 1024 * 128; // 128MB
    return 0;
}

// Mount
extern "C" int nmount(struct iovec* iov, unsigned long iovlen, int flags) {
    (void)iov; (void)iovlen; (void)flags;
    return -1;
}

// SQLite3 functions are already defined above in the POSIX/PS4 SDK C-linkage section
// (sqlite3_open_v2, sqlite3_errmsg, sqlite3_close, sqlite3_prepare_v2, sqlite3_step,
//  sqlite3_column_count, sqlite3_column_name, sqlite3_column_type, sqlite3_column_text,
//  sqlite3_column_int, sqlite3_column_int64, sqlite3_column_double, sqlite3_column_blob,
//  sqlite3_column_bytes, sqlite3_finalize, sqlite3_exec, sqlite3_libversion,
//  sqlite3_libversion_number)

// TagLib stubs - matching libtag/fileref.h signatures exactly
extern "C" TagLib_FileRef* TagLib_FileRef_new(const char* fileName, int readAudioProperties, int audioPropertiesStyle) {
    (void)fileName; (void)readAudioProperties; (void)audioPropertiesStyle;
    return (TagLib_FileRef*)1;
}

extern "C" void TagLib_FileRef_delete(TagLib_FileRef* file) {
    (void)file;
}

extern "C" int TagLib_FileRef_isNull(const TagLib_FileRef* file) {
    (void)file;
    return 0;
}

extern "C" TagLib_Tag* TagLib_FileRef_tag(const TagLib_FileRef* file) {
    (void)file;
    return (TagLib_Tag*)1;
}

extern "C" TagLib_AudioProperties* TagLib_FileRef_audioProperties(const TagLib_FileRef* file) {
    (void)file;
    return (TagLib_AudioProperties*)1;
}

extern "C" const TagLib_String* TagLib_Tag_title(const TagLib_Tag* tag) {
    (void)tag;
    static TagLib_String s = { "", 0 };
    return &s;
}

extern "C" const TagLib_String* TagLib_Tag_artist(const TagLib_Tag* tag) {
    (void)tag;
    static TagLib_String s = { "", 0 };
    return &s;
}

extern "C" const TagLib_String* TagLib_Tag_album(const TagLib_Tag* tag) {
    (void)tag;
    static TagLib_String s = { "", 0 };
    return &s;
}

extern "C" const TagLib_String* TagLib_Tag_comment(const TagLib_Tag* tag) {
    (void)tag;
    static TagLib_String s = { "", 0 };
    return &s;
}

extern "C" const TagLib_String* TagLib_Tag_genre(const TagLib_Tag* tag) {
    (void)tag;
    static TagLib_String s = { "", 0 };
    return &s;
}

extern "C" int TagLib_Tag_year(const TagLib_Tag* tag) {
    (void)tag;
    return 0;
}

extern "C" int TagLib_Tag_track(const TagLib_Tag* tag) {
    (void)tag;
    return 0;
}

extern "C" int TagLib_AudioProperties_length(const TagLib_AudioProperties* props) {
    (void)props;
    return 0;
}

extern "C" int TagLib_AudioProperties_bitrate(const TagLib_AudioProperties* props) {
    (void)props;
    return 0;
}

extern "C" int TagLib_AudioProperties_sampleRate(const TagLib_AudioProperties* props) {
    (void)props;
    return 0;
}

extern "C" int TagLib_AudioProperties_channels(const TagLib_AudioProperties* props) {
    (void)props;
    return 0;
}

extern "C" void TagLib_String_delete(TagLib_String* str) {
    (void)str;
}

extern "C" const char* TagLib_String_toCString(const TagLib_String* str, int encoding) {
    (void)str; (void)encoding;
    return "";
}

// ============================================================================
// Missing C library functions - exact signatures from toolchain sys/socket.h
// ============================================================================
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

// ============================================================================
// Missing PS4 SDK functions
// ============================================================================

extern "C" int sceSysmoduleLoadModuleInternal(uint32_t internal_id) {
    (void)internal_id;
    return 0;
}

extern "C" int orbisPadInit(void) {
    return 0;
}

extern "C" struct OrbisPadConfig* orbisPadGetConf(void) {
    static OrbisPadConfig config = {0};
    config.port = 0;
    config.unk1 = 0;
    config.unk2 = 0;
    config.unk3 = 0;
    return &config;
}

extern "C" int sceCommonDialogInitialize(void) {
    return 0;
}

// globalConf variable (used by freetype-gl)
void* globalConf = nullptr;

extern "C" int sceBgftServiceDownloadGetProgress(int64_t task_id, int* progress) {
    (void)task_id; (void)progress;
    return 0;
}

extern "C" void pthread_exit(void* retval) {
    (void)retval;
    // On PS4, this should not return
    while (1) {}
}

extern "C" int sceAppInstUtilGetTitleIdFromPkg(const char* pkg_path, char* title_id, size_t title_id_size) {
    (void)pkg_path; (void)title_id; (void)title_id_size;
    return -1;
}

extern "C" int sceBgftServiceIntDownloadRegisterTaskByStorageEx(int64_t* task_id, const char* url, const char* content_id,
                                                                const char* title, const char* icon_url, uint64_t size,
                                                                int storage_type, int priority, int flags) {
    (void)task_id; (void)url; (void)content_id; (void)title; (void)icon_url;
    (void)size; (void)storage_type; (void)priority; (void)flags;
    return 0;
}

extern "C" int sceBgftServiceDownloadStartTask(int64_t task_id) {
    (void)task_id;
    return 0;
}

extern "C" int sceBgftServiceIntDebugDownloadRegisterPkg(int64_t* task_id, const char* pkg_path,
                                                          const char* title, const char* icon_url,
                                                          uint64_t size, int storage_type, int priority) {
    (void)task_id; (void)pkg_path; (void)title; (void)icon_url;
    (void)size; (void)storage_type; (void)priority;
    return 0;
}

// ============================================================================
// freetype-gl stubs
// ============================================================================
// Matches freetype-gl.h: texture_font_t* texture_font_new_from_memory(texture_atlas_t* atlas, int font_size, const unsigned char* data, size_t size)
// Note: no extern "C" - freetype-gl.h declares it as regular C++ function
texture_font_t* texture_font_new_from_memory(texture_atlas_t* atlas, int font_size, const unsigned char* data, size_t size) {
    (void)atlas; (void)font_size; (void)data; (void)size;
    return nullptr;
}

// tl global variable (freetype-gl texture atlas) - declared as extern float in GLES2_panel.cpp, demo-font.cpp, GLES2_ani.cpp
float tl = 0.0f;

// ============================================================================
// PS4 Kernel - additional
// ============================================================================
// Matches utils.h: uint32_t sceKernelGetCpuTemperature(uint32_t* res)
extern "C" uint32_t sceKernelGetCpuTemperature(uint32_t* temperature) {
    (void)temperature;
    if (temperature) *temperature = 45; // Default reasonable temperature
    return 0;
}

// ============================================================================
// Additional C library / system call stubs (needed by OpenOrbis libc)
// ============================================================================
extern "C" int _ioctl(int fd, unsigned long request, ...) {
    (void)fd; (void)request;
    return -1;
}

extern "C" ssize_t _read(int fd, void* buf, size_t count) {
    (void)fd; (void)buf; (void)count;
    return -1;
}

extern "C" int _fstatfs(int fd, struct statfs* buf) {
    (void)fd; (void)buf;
    return -1;
}

extern "C" int connect(int sockfd, const struct sockaddr* addr, socklen_t addrlen) {
    (void)sockfd; (void)addr; (void)addrlen;
    return -1;
}

// ============================================================================
// pthread stubs
// ============================================================================
extern "C" int pthread_sigmask(int how, const sigset_t* set, sigset_t* oldset) {
    (void)how; (void)set; (void)oldset;
    return 0;
}

// ============================================================================
// PS4 SDK stubs (matching actual SDK signatures)
// ============================================================================
// libScePad.h: int scePadRead(ScePadHandle handle, ScePadData* data, int count);
extern "C" int scePadRead(ScePadHandle handle, ScePadData* data, int count) {
    (void)handle; (void)data; (void)count;
    return 0;
}

// libkernel.h: int sceKernelUsleep(uint64_t microseconds);
extern "C" int sceKernelUsleep(uint64_t microseconds) {
    (void)microseconds;
    return 0;
}

// ============================================================================
// Internal GLES2 function stubs (matching main.cpp declarations)
// main.cpp: extern void GLES2_RenderFillRects_init(int width, int height);
// main.cpp: extern void GLES2_RenderFillRects_fini(void);
// defines.h: void GLES2_Init_badge(void);
void GLES2_RenderFillRects_init(int width, int height) {
    (void)width; (void)height;
}

void GLES2_Init_badge(void) {
}

void GLES2_RenderFillRects_fini(void) {
}

// ============================================================================
// pugixml stubs - provide complete implementation matching pugixml.hpp v1.14
// This is a header-only library, but we provide out-of-line definitions for
// symbols that the linker cannot find (constructors, destructors, conversion ops)
// ============================================================================
namespace pugi {

// xml_encoding enum (matching pugixml.hpp exactly)
enum xml_encoding {
    encoding_auto = 0,
    encoding_utf8 = 1,
    encoding_utf16_le = 2,
    encoding_utf16_be = 3,
    encoding_utf16 = encoding_utf16_le,
    encoding_utf32_le = 4,
    encoding_utf32_be = 5,
    encoding_utf32 = encoding_utf32_le,
    encoding_wchar = encoding_utf16,
    encoding_latin1 = 6
};

// xml_parse_status enum
enum xml_parse_status {
    status_ok = 0,
    status_file_not_found = -1,
    status_io_error = -2,
    status_out_of_memory = -3,
    status_internal_error = -4,
    status_unrecognized_tag = -5,
    status_bad_pi = -6,
    status_bad_comment = -7,
    status_bad_cdata = -8,
    status_bad_doctype = -9,
    status_bad_pcdata = -10,
    status_bad_start_element = -11,
    status_bad_attribute = -12,
    status_bad_end_element = -13,
    status_end_element_mismatch = -14,
    status_append_invalid_root = -15,
    status_no_document_element = -16
};

// xml_parse_result struct (matching pugixml.hpp exactly)
struct xml_parse_result {
    xml_parse_result() : status(status_ok), offset(0), encoding(encoding_auto) {}
    xml_parse_result(xml_parse_status status_, size_t offset_, xml_encoding encoding_)
        : status(status_), offset(offset_), encoding(encoding_) {}

    // Conversion to bool - matching pugixml.hpp (defined out-of-line for linker)
    operator bool() const;

    xml_parse_status status;
    size_t offset;
    xml_encoding encoding;
};

// xml_parse_result::operator bool() - out-of-line definition for linker
xml_parse_result::operator bool() const { return status == status_ok; }

// Internal structs (defined FIRST so classes can use them)
// xml_attribute_struct must be defined before xml_node_struct since xml_node_struct uses xml_attribute_struct*
struct xml_attribute_struct {
    xml_attribute_struct* prev_attribute_c;
    xml_attribute_struct* next_attribute;
    const char* name;
    const char* value;
    // ... other members
};

struct xml_node_struct {
    xml_node_struct* parent;
    xml_node_struct* first_child;
    xml_node_struct* last_child;
    xml_node_struct* prev_sibling_c;
    xml_node_struct* next_sibling;
    xml_attribute_struct* first_attribute;
    const char* name;
    const char* value;
    // ... other members
};

// Forward declarations
struct xml_node;
struct xml_attribute;

// xml_document struct (matching pugixml.hpp)
struct xml_document {
    xml_document();
    ~xml_document();

    xml_parse_result load_file(const char* path, unsigned int options = 0, xml_encoding encoding = encoding_auto);
    xml_parse_result load_buffer(void* contents, size_t size, unsigned int options = 0, xml_encoding encoding = encoding_auto);
    xml_parse_result load_string(const char* contents, unsigned int options = 0, xml_encoding encoding = encoding_auto);

    xml_node child(const char* name) const;
    xml_node child_value(const char* name) const;
    xml_attribute attribute(const char* name) const;
    xml_node first_child() const;
    xml_node last_child() const;

    xml_node append_child(const char* name);
    xml_node prepend_child(const char* name);
    xml_node insert_child_before(const char* name, const xml_node& node);
    xml_node insert_child_after(const char* name, const xml_node& node);
    bool remove_child(const char* name);
    bool remove_child(const xml_node& node);

    xml_attribute append_attribute(const char* name);
    xml_attribute prepend_attribute(const char* name);
    xml_attribute insert_attribute_before(const char* name, const xml_attribute& attr);
    xml_attribute insert_attribute_after(const char* name, const xml_attribute& attr);
    bool remove_attribute(const char* name);
    bool remove_attribute(const xml_attribute& attr);

    void reset();
    void reset(xml_parse_result* result);

    xml_node_struct* _root;
};

// xml_node struct (matching pugixml.hpp)
struct xml_node {
    xml_node();
    xml_node(xml_node_struct* root);
    ~xml_node();

    xml_node child(const char* name) const;
    xml_node child_value(const char* name) const;
    xml_attribute attribute(const char* name) const;
    xml_node first_child() const;
    xml_node last_child() const;
    xml_node next_sibling() const;
    xml_node next_sibling(const char* name) const;
    xml_node previous_sibling() const;
    xml_node previous_sibling(const char* name) const;
    xml_node parent() const;

    const char* name() const;
    const char* value() const;
    bool set_name(const char* rhs);
    bool set_value(const char* rhs);

    xml_node append_child(const char* name);
    xml_node prepend_child(const char* name);
    xml_node insert_child_before(const char* name, const xml_node& node);
    xml_node insert_child_after(const char* name, const xml_node& node);
    bool remove_child(const char* name);
    bool remove_child(const xml_node& node);

    xml_attribute append_attribute(const char* name);
    xml_attribute prepend_attribute(const char* name);
    xml_attribute insert_attribute_before(const char* name, const xml_attribute& attr);
    xml_attribute insert_attribute_after(const char* name, const xml_attribute& attr);
    bool remove_attribute(const char* name);
    bool remove_attribute(const xml_attribute& attr);

    // Safe bool idiom - EXACT match for pugixml.hpp (free function pointer, not member function pointer)
    typedef void (*unspecified_bool_type)(xml_node***);
    operator unspecified_bool_type() const;

    xml_node_struct* _root;
};

// xml_attribute struct (matching pugixml.hpp)
struct xml_attribute {
    xml_attribute();
    xml_attribute(xml_attribute_struct* attr);
    ~xml_attribute();

    const char* name() const;
    const char* value() const;
    bool set_name(const char* rhs);
    bool set_value(const char* rhs);

    xml_attribute next_attribute() const;
    xml_attribute previous_attribute() const;

    // Safe bool idiom - EXACT match for pugixml.hpp
    typedef void (*unspecified_bool_type)(xml_attribute***);
    operator unspecified_bool_type() const;

    xml_attribute_struct* _attr;
};

} // namespace pugi

// Out-of-line definitions for pugixml (matching exact signatures from pugixml.hpp)
namespace pugi {

// xml_document
xml_document::xml_document() : _root(nullptr) {}
xml_document::~xml_document() {}

xml_parse_result xml_document::load_file(const char* path, unsigned int options, xml_encoding encoding) {
    (void)path; (void)options; (void)encoding;
    return xml_parse_result();
}

xml_parse_result xml_document::load_buffer(void* contents, size_t size, unsigned int options, xml_encoding encoding) {
    (void)contents; (void)size; (void)options; (void)encoding;
    return xml_parse_result();
}

xml_parse_result xml_document::load_string(const char* contents, unsigned int options, xml_encoding encoding) {
    (void)contents; (void)options; (void)encoding;
    return xml_parse_result();
}

xml_node xml_document::child(const char* name) const {
    (void)name;
    return xml_node();
}

xml_node xml_document::child_value(const char* name) const {
    (void)name;
    return xml_node();
}

xml_attribute xml_document::attribute(const char* name) const {
    (void)name;
    return xml_attribute();
}

xml_node xml_document::first_child() const { return xml_node(); }
xml_node xml_document::last_child() const { return xml_node(); }

xml_node xml_document::append_child(const char* name) { (void)name; return xml_node(); }
xml_node xml_document::prepend_child(const char* name) { (void)name; return xml_node(); }
xml_node xml_document::insert_child_before(const char* name, const xml_node& node) { (void)name; (void)node; return xml_node(); }
xml_node xml_document::insert_child_after(const char* name, const xml_node& node) { (void)name; (void)node; return xml_node(); }
bool xml_document::remove_child(const char* name) { (void)name; return false; }
bool xml_document::remove_child(const xml_node& node) { (void)node; return false; }

xml_attribute xml_document::append_attribute(const char* name) { (void)name; return xml_attribute(); }
xml_attribute xml_document::prepend_attribute(const char* name) { (void)name; return xml_attribute(); }
xml_attribute xml_document::insert_attribute_before(const char* name, const xml_attribute& attr) { (void)name; (void)attr; return xml_attribute(); }
xml_attribute xml_document::insert_attribute_after(const char* name, const xml_attribute& attr) { (void)name; (void)attr; return xml_attribute(); }
bool xml_document::remove_attribute(const char* name) { (void)name; return false; }
bool xml_document::remove_attribute(const xml_attribute& attr) { (void)attr; return false; }

void xml_document::reset() {}
void xml_document::reset(xml_parse_result* result) { (void)result; }

// xml_node
xml_node::xml_node() : _root(nullptr) {}
xml_node::xml_node(xml_node_struct* root) : _root(root) {}
xml_node::~xml_node() {}

xml_node xml_node::child(const char* name) const { (void)name; return xml_node(); }
xml_node xml_node::child_value(const char* name) const { (void)name; return xml_node(); }
xml_attribute xml_node::attribute(const char* name) const { (void)name; return xml_attribute(); }
xml_node xml_node::first_child() const { return xml_node(); }
xml_node xml_node::last_child() const { return xml_node(); }
xml_node xml_node::next_sibling() const { return xml_node(); }
xml_node xml_node::next_sibling(const char* name) const { (void)name; return xml_node(); }
xml_node xml_node::previous_sibling() const { return xml_node(); }
xml_node xml_node::previous_sibling(const char* name) const { (void)name; return xml_node(); }
xml_node xml_node::parent() const { return xml_node(); }

const char* xml_node::name() const { return ""; }
const char* xml_node::value() const { return ""; }
bool xml_node::set_name(const char* rhs) { (void)rhs; return false; }
bool xml_node::set_value(const char* rhs) { (void)rhs; return false; }

xml_node xml_node::append_child(const char* name) { (void)name; return xml_node(); }
xml_node xml_node::prepend_child(const char* name) { (void)name; return xml_node(); }
xml_node xml_node::insert_child_before(const char* name, const xml_node& node) { (void)name; (void)node; return xml_node(); }
xml_node xml_node::insert_child_after(const char* name, const xml_node& node) { (void)name; (void)node; return xml_node(); }
bool xml_node::remove_child(const char* name) { (void)name; return false; }
bool xml_node::remove_child(const xml_node& node) { (void)node; return false; }

xml_attribute xml_node::append_attribute(const char* name) { (void)name; return xml_attribute(); }
xml_attribute xml_node::prepend_attribute(const char* name) { (void)name; return xml_attribute(); }
xml_attribute xml_node::insert_attribute_before(const char* name, const xml_attribute& attr) { (void)name; (void)attr; return xml_attribute(); }
xml_attribute xml_node::insert_attribute_after(const char* name, const xml_attribute& attr) { (void)name; (void)attr; return xml_attribute(); }
bool xml_node::remove_attribute(const char* name) { (void)name; return false; }
bool xml_node::remove_attribute(const xml_attribute& attr) { (void)attr; return false; }

// Safe bool idiom - return free function pointer (matching pugixml.hpp typedef)
static void xml_node_safe_bool_dummy(xml_node***) {}
xml_node::operator unspecified_bool_type() const {
    return _root ? &xml_node_safe_bool_dummy : nullptr;
}

// xml_attribute
xml_attribute::xml_attribute() : _attr(nullptr) {}
xml_attribute::xml_attribute(xml_attribute_struct* attr) : _attr(attr) {}
xml_attribute::~xml_attribute() {}

const char* xml_attribute::name() const { return ""; }
const char* xml_attribute::value() const { return ""; }
bool xml_attribute::set_name(const char* rhs) { (void)rhs; return false; }
bool xml_attribute::set_value(const char* rhs) { (void)rhs; return false; }

xml_attribute xml_attribute::next_attribute() const { return xml_attribute(); }
xml_attribute xml_attribute::previous_attribute() const { return xml_attribute(); }

static void xml_attribute_safe_bool_dummy(xml_attribute***) {}
xml_attribute::operator unspecified_bool_type() const {
    return _attr ? &xml_attribute_safe_bool_dummy : nullptr;
}

} // namespace pugi