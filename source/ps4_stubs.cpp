/*
 * PS4 System Call Stubs for OpenOrbis toolchain
 * Provides minimal implementations for PS4 SDK functions used by Itemzflow
 * This allows linking without the official PS4 SDK stub libraries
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
#include <sys/resource.h>  // for rlimit
#include <sys/socket.h>    // for sockaddr, socklen_t
#include <sys/uio.h>       // for iovec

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
        result->button_id = 0;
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
// SceImeDialog (IME Dialog) Stubs
// ============================================================

int sceImeDialogInitialize(void) {
    return 0;
}

void sceImeDialogTerminate(void) {
}

int sceImeDialogOpen(const OrbisImeDialogParam* param) {
    (void)param;
    return 0;
}

int sceImeDialogClose(void) {
    return 0;
}

OrbisCommonDialogStatus sceImeDialogUpdateStatus(void) {
    return ORBIS_COMMON_DIALOG_STATUS_FINISHED;
}

int sceImeDialogGetResult(OrbisImeDialogResult* result) {
    if (result) {
        result->status = 0;
        result->input_text[0] = '\0';
        result->input_text_length = 0;
    }
    return 0;
}

int sceImeDialogGetDefaultParam(OrbisImeDialogParam* param, OrbisImeDialogMode mode) {
    (void)param;
    (void)mode;
    return 0;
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
// Kernel Syscall Stubs
// ============================================================

extern "C" {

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

void* dlsym(void* handle, const char* symbol) {
    (void)handle;
    (void)symbol;
    return NULL;
}

int dlclose(void* handle) {
    (void)handle;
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

size_t sceKernelGetDirectMemorySize(void) {
    return 0;
}

// System call stubs for nmount, sys_unmount, statfs
int nmount(struct iovec* iov, unsigned int niov, int flags) {
    (void)iov;
    (void)niov;
    (void)flags;
    return 0;
}

int sys_unmount(const char* path, int flags) {
    (void)path;
    (void)flags;
    return 0;
}

int statfs(const char* path, struct statfs* buf) {
    (void)path;
    (void)buf;
    return 0;
}

int fstatfs(int fd, struct statfs* buf) {
    (void)fd;
    (void)buf;
    return -1;
}

// Additional missing system calls
int sysctlbyname(const char* name, void* oldp, size_t* oldlenp, void* newp, size_t newlen) {
    (void)name;
    (void)oldp;
    (void)oldlenp;
    (void)newp;
    (void)newlen;
    return 0;
}

// PS4 kernel memory functions
int sceKernelAvailableFlexibleMemorySize(size_t* free_mem) {
    if (free_mem) *free_mem = 0x4000000; // 64MB default
    return 0;
}

// Missing POSIX functions
uid_t getuid(void) {
    return 0;
}

int backtrace(void** buffer, int size) {
    (void)buffer;
    (void)size;
    return 0;
}

} // extern "C" for system call stubs

// ============================================================
// PS4 SDK Function Stubs - Properly organized by linkage
// ============================================================

// Functions from defines.h - sceKernelLoadStartModule is NOT in extern "C" (C++ linkage)
int sceKernelLoadStartModule(const char* path, int flags, void* argp, int argp_size, int* modid, int* ret) {
    (void)path;
    (void)flags;
    (void)argp;
    (void)argp_size;
    (void)modid;
    (void)ret;
    return 0;
}

// ============================================================
// Functions from utils.h extern "C" block (lines 466-545)
// These need extern "C" linkage
// ============================================================

extern "C" {

// SceSystemService
int sceSystemServiceGetAppIdOfBigApp(void) {
    return 0;
}

// NOTE: sceSystemServiceKillApp has CONFLICTING declarations:
// - utils.cpp (line 161): 4 params (appid, opt, method, reason) - USED IN CODE
// - utils.h (line 469): 1 param (pid) - DECLARED FOR OTHER FILES
// We provide the 4-param version as it's the one actually implemented/called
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

// SceKernel memory
// sceKernelAvailableFlexibleMemorySize already defined above in system call stubs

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

// orbisFile
extern size_t _orbisFile_lastopenFile_size;
unsigned char* orbisFileGetFileContent(const char* filename) {
    _orbisFile_lastopenFile_size = 0;
    return NULL;
}

// Syscalls (from utils.cpp extern "C" block lines 125-137)
int64_t sys_dynlib_load_prx(char* prxPath, int* moduleID) {
    (void)prxPath;
    (void)moduleID;
    return 0;
}

int64_t sys_dynlib_unload_prx(int64_t prxID) {
    (void)prxID;
    return 0;
}

int64_t sys_dynlib_dlsym(int64_t moduleHandle, const char* functionName, void* destFuncOffset) {
    (void)moduleHandle;
    (void)functionName;
    (void)destFuncOffset;
    return 0;
}

} // extern "C" for utils.h functions

// ============================================================
// Functions from utils.cpp extern "C" block (lines 161-172)
// These are forward declarations in utils.cpp for internal use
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

} // extern "C" for utils.cpp functions

// ============================================================
// Functions from installpkg.h extern "C" block (lines 172-204)
// ============================================================

extern "C" {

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

} // extern "C" for installpkg.h functions

// ============================================================
// Functions from net.h extern "C" block
// ============================================================

extern "C" {

int sceNetCtlInit(void) {
    return 0;
}

int sceNetCtlGetInfo(int info_id, void* info) {
    (void)info_id;
    (void)info;
    return 0;
}

} // extern "C" for net.h functions

// ============================================================
// Functions from log.cpp / other sources
// ============================================================

extern "C" {

int sceKernelDebugOutText(int DBG_CHANNEL, const char* text) {
    (void)DBG_CHANNEL;
    (void)text;
    return 0;
}

} // extern "C" for log.cpp functions

// ============================================================
// Custom functions used in codebase (C linkage)
// ============================================================

extern "C" {

int loadModulesVanilla(void) {
    return 0;
}

// pthread_getthreadid_np - declared as extern "C" int in sig_handler.cpp:170
int pthread_getthreadid_np(void) {
    return 1;
}

// Dumper function (declared in defines.h with extern "C")
int Dumper(Dumper_Options* options) {
    (void)options;
    return 0;
}

} // extern "C" for custom C-linkage functions

// ============================================================
// Global variables (from headers)
// ============================================================

// tl - text length (declared in GLES2_common.h:818 as extern float tl)
float tl = 0.0f;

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

// Additional POSIX functions required by libc++ filesystem (C linkage)
extern "C" {

int mkdir(const char* path, mode_t mode) {
    (void)path;
    (void)mode;
    return 0;
}

int rmdir(const char* path) {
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

int fchown(int fd, int owner, int group) {
    (void)fd;
    (void)owner;
    (void)group;
    return 0;
}

int chown(const char* path, int owner, int group) {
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

int truncate(const char* path, off_t length) {
    (void)path;
    (void)length;
    return 0;
}

int ftruncate(int fd, off_t length) {
    (void)fd;
    (void)length;
    return 0;
}

int chdir(const char* path) {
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

size_t sceKernelGetDirectMemorySize(void) {
    return 0;
}

// pthread stubs - PS4 uses its own threading, these are no-ops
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

int pthread_cond_broadcast(pthread_cond_t* cond) {
    (void)cond;
    return 0;
}

int pthread_cond_timedwait(pthread_cond_t* cond, pthread_mutex_t* mutex, const struct timespec* abstime) {
    (void)cond;
    (void)mutex;
    (void)abstime;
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

int pthread_once(pthread_once_t* once_control, void (*init_routine)(void)) {
    (void)once_control;
    (void)init_routine;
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

int pthread_self(void) {
    return 1;
}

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

// GLES2/EGL stubs (OpenGL ES 2.0 for PS4 via orbisGl)
// These are minimal stubs - actual implementation is in orbisGl library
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
void glBlendFuncSeparate(GLenum sfactorRGB, GLenum dfactorRGB, GLenum sfactorAlpha, GLenum dfactorAlpha) { (void)sfactorRGB; (void)dfactorRGB; (void)sfactorAlpha; (void)dfactorAlpha; }
void glBufferData(GLenum target, GLsizeiptr size, const void* data, GLenum usage) { (void)target; (void)size; (void)data; (void)usage; }
void glBufferSubData(GLenum target, GLintptr offset, GLsizeiptr size, const void* data) { (void)target; (void)offset; (void)size; (void)data; }
GLenum glCheckFramebufferStatus(GLenum target) { (void)target; return GL_FRAMEBUFFER_COMPLETE; }
void glClear(GLbitfield mask) { (void)mask; }
void glClearColor(GLclampf red, GLclampf green, GLclampf blue, GLclampf alpha) { (void)red; (void)green; (void)blue; (void)alpha; }
void glClearDepthf(GLclampf depth) { (void)depth; }
void glClearStencil(GLint s) { (void)s; }
void glColorMask(GLboolean red, GLboolean green, GLboolean blue, GLboolean alpha) { (void)red; (void)green; (void)blue; (void)alpha; }
void glCompileShader(GLuint shader) { (void)shader; }
void glCompressedTexImage2D(GLenum target, GLint level, GLenum internalformat, GLsizei width, GLsizei height, GLint border, GLsizei imageSize, const void* data) { (void)target; (void)level; (void)internalformat; (void)width; (void)height; (void)border; (void)imageSize; (void)data; }
void glCompressedTexSubImage2D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLsizei imageSize, const void* data) { (void)target; (void)level; (void)xoffset; (void)yoffset; (void)width; (void)height; (void)format; (void)imageSize; (void)data; }
void glCopyTexImage2D(GLenum target, GLint level, GLenum internalformat, GLint x, GLint y, GLsizei width, GLsizei height, GLint border) { (void)target; (void)level; (void)internalformat; (void)x; (void)y; (void)width; (void)height; (void)border; }
void glCopyTexSubImage2D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint x, GLint y, GLsizei width, GLsizei height) { (void)target; (void)level; (void)xoffset; (void)yoffset; (void)x; (void)y; (void)width; (void)height; }
GLuint glCreateProgram(void) { return 0; }
GLuint glCreateShader(GLenum type) { (void)type; return 0; }
void glCullFace(GLenum mode) { (void)mode; }
void glDeleteBuffers(GLsizei n, const GLuint* buffers) { (void)n; (void)buffers; }
void glDeleteFramebuffers(GLsizei n, const GLuint* framebuffers) { (void)n; (void)framebuffers; }
void glDeleteProgram(GLuint program) { (void)program; }
void glDeleteRenderbuffers(GLsizei n, const GLuint* renderbuffers) { (void)n; (void)renderbuffers; }
void glDeleteShader(GLuint shader) { (void)shader; }
void glDeleteTextures(GLsizei n, const GLuint* textures) { (void)n; (void)textures; }
void glDepthFunc(GLenum func) { (void)func; }
void glDepthMask(GLboolean flag) { (void)flag; }
void glDepthRangef(GLclampf near_val, GLclampf far_val) { (void)near_val; (void)far_val; }
void glDetachShader(GLuint program, GLuint shader) { (void)program; (void)shader; }
void glDisable(GLenum cap) { (void)cap; }
void glDisableVertexAttribArray(GLuint index) { (void)index; }
void glDrawArrays(GLenum mode, GLint first, GLsizei count) { (void)mode; (void)first; (void)count; }
void glDrawElements(GLenum mode, GLsizei count, GLenum type, const void* indices) { (void)mode; (void)count; (void)type; (void)indices; }
void glEnable(GLenum cap) { (void)cap; }
void glEnableVertexAttribArray(GLuint index) { (void)index; }
void glFinish(void) {}
void glFlush(void) {}
void glFramebufferRenderbuffer(GLenum target, GLenum attachment, GLenum renderbuffertarget, GLuint renderbuffer) { (void)target; (void)attachment; (void)renderbuffertarget; (void)renderbuffer; }
void glFramebufferTexture2D(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level) { (void)target; (void)attachment; (void)textarget; (void)texture; (void)level; }
void glFrontFace(GLenum mode) { (void)mode; }
void glGenBuffers(GLsizei n, GLuint* buffers) { (void)n; (void)buffers; }
void glGenFramebuffers(GLsizei n, GLuint* framebuffers) { (void)n; (void)framebuffers; }
void glGenRenderbuffers(GLsizei n, GLuint* renderbuffers) { (void)n; (void)renderbuffers; }
void glGenTextures(GLsizei n, GLuint* textures) { (void)n; (void)textures; }
void glGenerateMipmap(GLenum target) { (void)target; }
void glGetActiveAttrib(GLuint program, GLuint index, GLsizei bufSize, GLsizei* length, GLint* size, GLenum* type, GLchar* name) { (void)program; (void)index; (void)bufSize; (void)length; (void)size; (void)type; (void)name; }
void glGetActiveUniform(GLuint program, GLuint index, GLsizei bufSize, GLsizei* length, GLint* size, GLenum* type, GLchar* name) { (void)program; (void)index; (void)bufSize; (void)length; (void)size; (void)type; (void)name; }
void glGetAttachedShaders(GLuint program, GLsizei maxCount, GLsizei* count, GLuint* shaders) { (void)program; (void)maxCount; (void)count; (void)shaders; }
GLint glGetAttribLocation(GLuint program, const GLchar* name) { (void)program; (void)name; return -1; }
void glGetBooleanv(GLenum pname, GLboolean* params) { (void)pname; (void)params; }
void glGetBufferParameteriv(GLenum target, GLenum pname, GLint* params) { (void)target; (void)pname; (void)params; }
GLenum glGetError(void) { return GL_NO_ERROR; }
void glGetFloatv(GLenum pname, GLfloat* params) { (void)pname; (void)params; }
void glGetFramebufferAttachmentParameteriv(GLenum target, GLenum attachment, GLenum pname, GLint* params) { (void)target; (void)attachment; (void)pname; (void)params; }
void glGetIntegerv(GLenum pname, GLint* params) { (void)pname; (void)params; }
void glGetProgramiv(GLuint program, GLenum pname, GLint* params) { (void)program; (void)pname; (void)params; }
void glGetProgramInfoLog(GLuint program, GLsizei bufSize, GLsizei* length, GLchar* infoLog) { (void)program; (void)bufSize; (void)length; (void)infoLog; }
void glGetRenderbufferParameteriv(GLenum target, GLenum pname, GLint* params) { (void)target; (void)pname; (void)params; }
void glGetShaderiv(GLuint shader, GLenum pname, GLint* params) { (void)shader; (void)pname; (void)params; }
void glGetShaderInfoLog(GLuint shader, GLsizei bufSize, GLsizei* length, GLchar* infoLog) { (void)shader; (void)bufSize; (void)length; (void)infoLog; }
void glGetShaderPrecisionFormat(GLenum shadertype, GLenum precisiontype, GLint* range, GLint* precision) { (void)shadertype; (void)precisiontype; (void)range; (void)precision; }
void glGetShaderSource(GLuint shader, GLsizei bufSize, GLsizei* length, GLchar* source) { (void)shader; (void)bufSize; (void)length; (void)source; }
const GLubyte* glGetString(GLenum name) { (void)name; return (const GLubyte*)""; }
void glGetTexParameterfv(GLenum target, GLenum pname, GLfloat* params) { (void)target; (void)pname; (void)params; }
void glGetTexParameteriv(GLenum target, GLenum pname, GLint* params) { (void)target; (void)pname; (void)params; }
void glGetUniformfv(GLuint program, GLint location, GLfloat* params) { (void)program; (void)location; (void)params; }
void glGetUniformiv(GLuint program, GLint location, GLint* params) { (void)program; (void)location; (void)params; }
GLint glGetUniformLocation(GLuint program, const GLchar* name) { (void)program; (void)name; return -1; }
void glGetVertexAttribfv(GLuint index, GLenum pname, GLfloat* params) { (void)index; (void)pname; (void)params; }
void glGetVertexAttribiv(GLuint index, GLenum pname, GLint* params) { (void)index; (void)pname; (void)params; }
void glGetVertexAttribPointerv(GLuint index, GLenum pname, void** pointer) { (void)index; (void)pname; (void)pointer; }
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
void glReadPixels(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, void* pixels) { (void)x; (void)y; (void)width; (void)height; (void)format; (void)type; (void)pixels; }
void glReleaseShaderCompiler(void) {}
void glRenderbufferStorage(GLenum target, GLenum internalformat, GLsizei width, GLsizei height) { (void)target; (void)internalformat; (void)width; (void)height; }
void glSampleCoverage(GLclampf value, GLboolean invert) { (void)value; (void)invert; }
void glScissor(GLint x, GLint y, GLsizei width, GLsizei height) { (void)x; (void)y; (void)width; (void)height; }
void glShaderBinary(GLsizei count, const GLuint* shaders, GLenum binaryformat, const void* binary, GLsizei length) { (void)count; (void)shaders; (void)binaryformat; (void)binary; (void)length; }
void glShaderSource(GLuint shader, GLsizei count, const GLchar** string, const GLint* length) { (void)shader; (void)count; (void)string; (void)length; }
void glStencilFunc(GLenum func, GLint ref, GLuint mask) { (void)func; (void)ref; (void)mask; }
void glStencilFuncSeparate(GLenum face, GLenum func, GLint ref, GLuint mask) { (void)face; (void)func; (void)ref; (void)mask; }
void glStencilMask(GLuint mask) { (void)mask; }
void glStencilMaskSeparate(GLenum face, GLuint mask) { (void)face; (void)mask; }
void glStencilOp(GLenum fail, GLenum zfail, GLenum zpass) { (void)fail; (void)zfail; (void)zpass; }
void glStencilOpSeparate(GLenum face, GLenum fail, GLenum zfail, GLenum zpass) { (void)face; (void)fail; (void)zfail; (void)zpass; }
void glTexImage2D(GLenum target, GLint level, GLenum internalformat, GLsizei width, GLsizei height, GLint border, GLenum format, GLenum type, const void* pixels) { (void)target; (void)level; (void)internalformat; (void)width; (void)height; (void)border; (void)format; (void)type; (void)pixels; }
void glTexParameterf(GLenum target, GLenum pname, GLfloat param) { (void)target; (void)pname; (void)param; }
void glTexParameterfv(GLenum target, GLenum pname, const GLfloat* params) { (void)target; (void)pname; (void)params; }
void glTexParameteri(GLenum target, GLenum pname, GLint param) { (void)target; (void)pname; (void)param; }
void glTexParameteriv(GLenum target, GLenum pname, const GLint* params) { (void)target; (void)pname; (void)params; }
void glTexSubImage2D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLenum type, const void* pixels) { (void)target; (void)level; (void)xoffset; (void)yoffset; (void)width; (void)height; (void)format; (void)type; (void)pixels; }
void glUniform1f(GLint location, GLfloat v0) { (void)location; (void)v0; }
void glUniform1fv(GLint location, GLsizei count, const GLfloat* value) { (void)location; (void)count; (void)value; }
void glUniform1i(GLint location, GLint v0) { (void)location; (void)v0; }
void glUniform1iv(GLint location, GLsizei count, const GLint* value) { (void)location; (void)count; (void)value; }
void glUniform2f(GLint location, GLfloat v0, GLfloat v1) { (void)location; (void)v0; (void)v1; }
void glUniform2fv(GLint location, GLsizei count, const GLfloat* value) { (void)location; (void)count; (void)value; }
void glUniform2i(GLint location, GLint v0, GLint v1) { (void)location; (void)v0; (void)v1; }
void glUniform2iv(GLint location, GLsizei count, const GLint* value) { (void)location; (void)count; (void)value; }
void glUniform3f(GLint location, GLfloat v0, GLfloat v1, GLfloat v2) { (void)location; (void)v0; (void)v1; (void)v2; }
void glUniform3fv(GLint location, GLsizei count, const GLfloat* value) { (void)location; (void)count; (void)value; }
void glUniform3i(GLint location, GLint v0, GLint v1, GLint v2) { (void)location; (void)v0; (void)v1; (void)v2; }
void glUniform3iv(GLint location, GLsizei count, const GLint* value) { (void)location; (void)count; (void)value; }
void glUniform4f(GLint location, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3) { (void)location; (void)v0; (void)v1; (void)v2; (void)v3; }
void glUniform4fv(GLint location, GLsizei count, const GLfloat* value) { (void)location; (void)count; (void)value; }
void glUniform4i(GLint location, GLint v0, GLint v1, GLint v2, GLint v3) { (void)location; (void)v0; (void)v1; (void)v2; (void)v3; }
void glUniform4iv(GLint location, GLsizei count, const GLint* value) { (void)location; (void)count; (void)value; }
void glUniformMatrix2fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat* value) { (void)location; (void)count; (void)transpose; (void)value; }
void glUniformMatrix3fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat* value) { (void)location; (void)count; (void)transpose; (void)value; }
void glUniformMatrix4fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat* value) { (void)location; (void)count; (void)transpose; (void)value; }
void glUseProgram(GLuint program) { (void)program; }
void glValidateProgram(GLuint program) { (void)program; }
void glVertexAttrib1f(GLuint index, GLfloat x) { (void)index; (void)x; }
void glVertexAttrib1fv(GLuint index, const GLfloat* v) { (void)index; (void)v; }
void glVertexAttrib2f(GLuint index, GLfloat x, GLfloat y) { (void)index; (void)x; (void)y; }
void glVertexAttrib2fv(GLuint index, const GLfloat* v) { (void)index; (void)v; }
void glVertexAttrib3f(GLuint index, GLfloat x, GLfloat y, GLfloat z) { (void)index; (void)x; (void)y; (void)z; }
void glVertexAttrib3fv(GLuint index, const GLfloat* v) { (void)index; (void)v; }
void glVertexAttrib4f(GLuint index, GLfloat x, GLfloat y, GLfloat z, GLfloat w) { (void)index; (void)x; (void)y; (void)z; (void)w; }
void glVertexAttrib4fv(GLuint index, const GLfloat* v) { (void)index; (void)v; }
void glVertexAttribPointer(GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const void* pointer) { (void)index; (void)size; (void)type; (void)normalized; (void)stride; (void)pointer; }
void glViewport(GLint x, GLint y, GLsizei width, GLsizei height) { (void)x; (void)y; (void)width; (void)height; }

// EGL stubs
EGLDisplay eglGetDisplay(EGLNativeDisplayType display_id) { (void)display_id; return EGL_NO_DISPLAY; }
EGLBoolean eglInitialize(EGLDisplay dpy, EGLint* major, EGLint* minor) { (void)dpy; (void)major; (void)minor; return EGL_TRUE; }
EGLBoolean eglTerminate(EGLDisplay dpy) { (void)dpy; return EGL_TRUE; }
const char* eglQueryString(EGLDisplay dpy, EGLint name) { (void)dpy; (void)name; return ""; }
EGLBoolean eglGetConfigs(EGLDisplay dpy, EGLConfig* configs, EGLint config_size, EGLint* num_config) { (void)dpy; (void)configs; (void)config_size; (void)num_config; return EGL_TRUE; }
EGLBoolean eglChooseConfig(EGLDisplay dpy, const EGLint* attrib_list, EGLConfig* configs, EGLint config_size, EGLint* num_config) { (void)dpy; (void)attrib_list; (void)configs; (void)config_size; (void)num_config; return EGL_TRUE; }
EGLBoolean eglGetConfigAttrib(EGLDisplay dpy, EGLConfig config, EGLint attribute, EGLint* value) { (void)dpy; (void)config; (void)attribute; (void)value; return EGL_TRUE; }
EGLSurface eglCreateWindowSurface(EGLDisplay dpy, EGLConfig config, EGLNativeWindowType win, const EGLint* attrib_list) { (void)dpy; (void)config; (void)win; (void)attrib_list; return EGL_NO_SURFACE; }
EGLSurface eglCreatePbufferSurface(EGLDisplay dpy, EGLConfig config, const EGLint* attrib_list) { (void)dpy; (void)config; (void)attrib_list; return EGL_NO_SURFACE; }
EGLBoolean eglDestroySurface(EGLDisplay dpy, EGLSurface surface) { (void)dpy; (void)surface; return EGL_TRUE; }
EGLBoolean eglQuerySurface(EGLDisplay dpy, EGLSurface surface, EGLint attribute, EGLint* value) { (void)dpy; (void)surface; (void)attribute; (void)value; return EGL_TRUE; }
EGLContext eglCreateContext(EGLDisplay dpy, EGLConfig config, EGLContext share_context, const EGLint* attrib_list) { (void)dpy; (void)config; (void)share_context; (void)attrib_list; return EGL_NO_CONTEXT; }
EGLBoolean eglDestroyContext(EGLDisplay dpy, EGLContext ctx) { (void)dpy; (void)ctx; return EGL_TRUE; }
EGLBoolean eglMakeCurrent(EGLDisplay dpy, EGLSurface draw, EGLSurface read, EGLContext ctx) { (void)dpy; (void)draw; (void)read; (void)ctx; return EGL_TRUE; }
EGLContext eglGetCurrentContext(void) { return EGL_NO_CONTEXT; }
EGLSurface eglGetCurrentSurface(EGLint readdraw) { (void)readdraw; return EGL_NO_SURFACE; }
EGLDisplay eglGetCurrentDisplay(void) { return EGL_NO_DISPLAY; }
EGLBoolean eglQueryContext(EGLDisplay dpy, EGLContext ctx, EGLint attribute, EGLint* value) { (void)dpy; (void)ctx; (void)attribute; (void)value; return EGL_TRUE; }
EGLBoolean eglWaitClient(void) { return EGL_TRUE; }
EGLBoolean eglWaitGL(void) { return EGL_TRUE; }
EGLBoolean eglWaitNative(EGLint engine) { (void)engine; return EGL_TRUE; }
EGLBoolean eglSwapBuffers(EGLDisplay dpy, EGLSurface surface) { (void)dpy; (void)surface; return EGL_TRUE; }
EGLBoolean eglSwapInterval(EGLDisplay dpy, EGLint interval) { (void)dpy; (void)interval; return EGL_TRUE; }
EGLBoolean eglBindAPI(EGLenum api) { (void)api; return EGL_TRUE; }
EGLenum eglQueryAPI(void) { return EGL_OPENGL_ES_API; }
EGLBoolean eglReleaseThread(void) { return EGL_TRUE; }
EGLSurface eglCreatePixmapSurface(EGLDisplay dpy, EGLConfig config, EGLNativePixmapType pixmap, const EGLint* attrib_list) { (void)dpy; (void)config; (void)pixmap; (void)attrib_list; return EGL_NO_SURFACE; }

} // extern "C" for POSIX/GLES2/EGL functions