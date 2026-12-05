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
        result->unk0 = 0;
        result->unk1 = 0;
        result->unk2 = 0;
        result->unk3 = 0;
    }
    return 0;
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

void OrbisMsgDialogParamInitialize(OrbisMsgDialogParam* param) {
    if (param) {
        memset(param, 0, sizeof(OrbisMsgDialogParam));
        param->size = sizeof(OrbisMsgDialogParam);
    }
}

// ============================================================
// SceImeDialog (IME/Keyboard) Stubs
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
        result->size = sizeof(OrbisImeDialogResult);
        result->unk0 = 0;
        result->endstatus = ORBIS_IME_DIALOG_END_STATUS_OK;
        result->unk1 = 0;
        result->unk2 = 0;
    }
    return 0;
}

int sceImeDialogTerm(void) {
    return 0;
}

void OrbisImeDialogParamInitialize(OrbisImeDialogParam* param) {
    if (param) {
        memset(param, 0, sizeof(OrbisImeDialogParam));
        param->size = sizeof(OrbisImeDialogParam);
    }
}

// ============================================================
// SceCommonDialog Stubs
// ============================================================

int sceCommonDialogInitialize(void) {
    return 0;
}

void sceCommonDialogTerminate(void) {
}

int sceDialogInitialize(void) {
    return 0;
}

void sceDialogTerminate(void) {
}

int sceDialogOpen(const SceDialogParam* param, int* dialog_id) {
    (void)param;
    if (dialog_id) *dialog_id = 0;
    return 0;
}

int sceDialogClose(int dialog_id) {
    (void)dialog_id;
    return 0;
}

int sceDialogGetResult(int dialog_id, SceDialogResult* result) {
    (void)dialog_id;
    if (result) *result = SCE_DIALOG_RESULT_OK;
    return 0;
}

int sceDialogUpdateProgress(int dialog_id, float progress) {
    (void)dialog_id;
    (void)progress;
    return 0;
}

int sceDialogOpenKeyboard(const char* title, const char* initial_text, char* output_buffer, size_t buffer_size, int* dialog_id) {
    (void)title;
    (void)initial_text;
    (void)output_buffer;
    (void)buffer_size;
    if (dialog_id) *dialog_id = 0;
    return 0;
}

int sceDialogOpenIME(const char* title, const char* initial_text, char* output_buffer, size_t buffer_size, int* dialog_id) {
    (void)title;
    (void)initial_text;
    (void)output_buffer;
    (void)buffer_size;
    if (dialog_id) *dialog_id = 0;
    return 0;
}

// ============================================================
// SceAudioOut Stubs
// ============================================================

int sceAudioOutOpen(int port, int format, int channels, int sample_rate, int unk) {
    (void)port;
    (void)format;
    (void)channels;
    (void)sample_rate;
    (void)unk;
    return 0;
}

int sceAudioOutClose(int handle) {
    (void)handle;
    return 0;
}

int sceAudioOutOutput(int handle, void* buffer) {
    (void)handle;
    (void)buffer;
    return 0;
}

int sceAudioOutGetRestSample(int handle) {
    (void)handle;
    return 0;
}

int sceAudioOutSetVolume(int handle, int volume_l, int volume_r) {
    (void)handle;
    (void)volume_l;
    (void)volume_r;
    return 0;
}

// ============================================================
// orbisAudio Stubs
// ============================================================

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

int sceSysmoduleIsLoaded(int module) {
    (void)module;
    return 1;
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

int sceNetCtlInit(void) {
    return 0;
}

int sceNetCtlTerm(void) {
    return 0;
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

int sceUserServiceGetUserName(int user_id, char* name, size_t size) {
    (void)user_id;
    (void)name;
    (void)size;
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

int sceSysUtilSendSystemNotificationWithText(int type, const char* msg) {
    (void)type;
    (void)msg;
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

int sceHttpDeleteRequest(int req_id) {
    (void)req_id;
    return 0;
}

int sceHttpSendRequest(int req_id, const void* data, size_t size, int unk) {
    (void)req_id;
    (void)data;
    (void)size;
    (void)unk;
    return 0;
}

int sceHttpGetResponseHeader(int req_id, const char* name, void* value, size_t* size) {
    (void)req_id;
    (void)name;
    (void)value;
    (void)size;
    return 0;
}

int sceHttpReadData(int req_id, void* buffer, size_t size, int unk) {
    (void)req_id;
    (void)buffer;
    (void)size;
    (void)unk;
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

int sceSaveDataGetTitleInfo(void* info) {
    (void)info;
    return 0;
}

int sceSaveDataGetDirName(int user_id, const char* title_id, char* dir_name, size_t size) {
    (void)user_id;
    (void)title_id;
    (void)dir_name;
    (void)size;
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

int sceShellUIUtilOpenPsStore(const char* url) {
    (void)url;
    return 0;
}

// ============================================================
// SceSysCore Stubs
// ============================================================

int sceSysCoreGetSystemSwVersion(int* version) {
    if (version) *version = 0x09000000; // 9.00
    return 0;
}

// ============================================================
// Kernel / System Call Stubs
// ============================================================

int sys_unmount(const char* path, int flags) {
    (void)path;
    (void)flags;
    return 0;
}

int nmount(void* iov, int niov, int flags) {
    (void)iov;
    (void)niov;
    (void)flags;
    return 0;
}

int statfs(const char* path, void* buf) {
    (void)path;
    (void)buf;
    return 0;
}

// Additional POSIX filesystem/system call stubs (required by libc++ and libc)
int fchmod(int fd, int mode) {
    (void)fd;
    (void)mode;
    return 0;
}

int ftruncate(int fd, long length) {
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

int truncate(const char* path, long length) {
    (void)path;
    (void)length;
    return 0;
}

int getrlimit(int resource, void* rlim) {
    (void)resource;
    (void)rlim;
    return 0;
}

int cpuset_getaffinity(int level, int which, int id, size_t cpuset_size, void* cpuset) {
    (void)level;
    (void)which;
    (void)id;
    (void)cpuset_size;
    (void)cpuset;
    return 0;
}

int sceKernelGetDirectMemorySize(unsigned int* size) {
    if (size) *size = 0x40000000; // 1GB default
    return 0;
}

// pthread stubs (required by libc++)
int pthread_cond_signal(void* cond) {
    (void)cond;
    return 0;
}

int pthread_cond_timedwait(void* cond, void* mutex, const void* abstime) {
    (void)cond;
    (void)mutex;
    (void)abstime;
    return 0;
}

int pthread_mutexattr_init(void* attr) {
    (void)attr;
    return 0;
}

int pthread_mutexattr_settype(void* attr, int type) {
    (void)attr;
    (void)type;
    return 0;
}

int pthread_mutexattr_destroy(void* attr) {
    (void)attr;
    return 0;
}

int pthread_mutex_init(void* mutex, const void* attr) {
    (void)mutex;
    (void)attr;
    return 0;
}

int pthread_mutex_lock(void* mutex) {
    (void)mutex;
    return 0;
}

int pthread_mutex_unlock(void* mutex) {
    (void)mutex;
    return 0;
}

int pthread_cond_init(void* cond, const void* attr) {
    (void)cond;
    (void)attr;
    return 0;
}

int pthread_cond_destroy(void* cond) {
    (void)cond;
    return 0;
}

int pthread_cond_wait(void* cond, void* mutex) {
    (void)cond;
    (void)mutex;
    return 0;
}

int pthread_create(void* thread, const void* attr, void* (*start_routine)(void*), void* arg) {
    (void)thread;
    (void)attr;
    (void)start_routine;
    (void)arg;
    return 0;
}

int pthread_join(void* thread, void** retval) {
    (void)thread;
    (void)retval;
    return 0;
}

int pthread_detach(void* thread) {
    (void)thread;
    return 0;
}

int pthread_mutex_trylock(void* mutex) {
    (void)mutex;
    return 0;
}

// ============================================================
// TagLib Stubs
// ============================================================

TagLib_FileRef* TagLib_FileRef_new(const char* fileName, int readAudioProperties, int audioPropertiesStyle) {
    (void)fileName;
    (void)readAudioProperties;
    (void)audioPropertiesStyle;
    return nullptr;
}

void TagLib_FileRef_delete(TagLib_FileRef* file) {
    (void)file;
}

int TagLib_FileRef_isNull(const TagLib_FileRef* file) {
    (void)file;
    return 1;
}

TagLib_Tag* TagLib_FileRef_tag(const TagLib_FileRef* file) {
    (void)file;
    return nullptr;
}

TagLib_AudioProperties* TagLib_FileRef_audioProperties(const TagLib_FileRef* file) {
    (void)file;
    return nullptr;
}

const TagLib_String* TagLib_Tag_title(const TagLib_Tag* tag) {
    (void)tag;
    static TagLib_String empty = { nullptr, 0 };
    return &empty;
}

const TagLib_String* TagLib_Tag_artist(const TagLib_Tag* tag) {
    (void)tag;
    static TagLib_String empty = { nullptr, 0 };
    return &empty;
}

const TagLib_String* TagLib_Tag_album(const TagLib_Tag* tag) {
    (void)tag;
    static TagLib_String empty = { nullptr, 0 };
    return &empty;
}

const TagLib_String* TagLib_Tag_comment(const TagLib_Tag* tag) {
    (void)tag;
    static TagLib_String empty = { nullptr, 0 };
    return &empty;
}

const TagLib_String* TagLib_Tag_genre(const TagLib_Tag* tag) {
    (void)tag;
    static TagLib_String empty = { nullptr, 0 };
    return &empty;
}

int TagLib_Tag_year(const TagLib_Tag* tag) {
    (void)tag;
    return 0;
}

int TagLib_Tag_track(const TagLib_Tag* tag) {
    (void)tag;
    return 0;
}

int TagLib_AudioProperties_length(const TagLib_AudioProperties* props) {
    (void)props;
    return 0;
}

int TagLib_AudioProperties_bitrate(const TagLib_AudioProperties* props) {
    (void)props;
    return 0;
}

int TagLib_AudioProperties_sampleRate(const TagLib_AudioProperties* props) {
    (void)props;
    return 0;
}

int TagLib_AudioProperties_channels(const TagLib_AudioProperties* props) {
    (void)props;
    return 0;
}

const char* TagLib_String_toCString(const TagLib_String* str, int encoding) {
    (void)str;
    (void)encoding;
    return "";
}

void TagLib_String_delete(TagLib_String* str) {
    (void)str;
}

// ============================================================
// Dumper Stubs (for save game dumping)
// ============================================================

int dumperInit(void) {
    return 0;
}

void dumperFinish(void) {
}

int dumperDumpSaveData(const char* title_id, void* options) {
    (void)title_id;
    (void)options;
    return 0;
}

// ============================================================
// sqlite3 Stubs (minimal)
// ============================================================

typedef struct sqlite3 sqlite3;
typedef struct sqlite3_stmt sqlite3_stmt;

int sqlite3_open(const char* filename, sqlite3** ppDb) {
    (void)filename;
    (void)ppDb;
    return 1; // SQLITE_ERROR
}

int sqlite3_close(sqlite3* db) {
    (void)db;
    return 1;
}

int sqlite3_exec(sqlite3* db, const char* sql, int (*callback)(void*,int,char**,char**), void* arg, char** errmsg) {
    (void)db;
    (void)sql;
    (void)callback;
    (void)arg;
    (void)errmsg;
    return 1;
}

int sqlite3_prepare_v2(sqlite3* db, const char* zSql, int nByte, sqlite3_stmt** ppStmt, const char** pzTail) {
    (void)db;
    (void)zSql;
    (void)nByte;
    (void)ppStmt;
    (void)pzTail;
    return 1;
}

int sqlite3_step(sqlite3_stmt* stmt) {
    (void)stmt;
    return 101; // SQLITE_DONE
}

int sqlite3_column_int(sqlite3_stmt* stmt, int i) {
    (void)stmt;
    (void)i;
    return 0;
}

const unsigned char* sqlite3_column_text(sqlite3_stmt* stmt, int i) {
    (void)stmt;
    (void)i;
    return nullptr;
}

int sqlite3_finalize(sqlite3_stmt* stmt) {
    (void)stmt;
    return 1;
}

const char* sqlite3_errmsg(sqlite3* db) {
    (void)db;
    return "sqlite3 stub";
}

// ============================================================
// orbisGl Stubs
// ============================================================

int orbisGlInit(void) {
    return 0;
}

void orbisGlFinish(void) {
}

int orbisGlCreateContext(void* params) {
    (void)params;
    return 0;
}

void orbisGlDestroyContext(int ctx) {
    (void)ctx;
}

int orbisGlMakeCurrent(int ctx) {
    (void)ctx;
    return 0;
}

int orbisGlSwapBuffers(int ctx) {
    (void)ctx;
    return 0;
}

// ============================================================
// GLES2 (OpenGL ES 2.0) Stubs
// These replace linking against libGLESv2 which doesn't exist in OpenOrbis
// ============================================================

// Shader/Program management
unsigned int glCreateProgram(void) {
    return 1; // Return dummy program ID
}

void glDeleteProgram(unsigned int program) {
    (void)program;
}

unsigned int glCreateShader(unsigned int type) {
    (void)type;
    return 1; // Return dummy shader ID
}

void glDeleteShader(unsigned int shader) {
    (void)shader;
}

void glShaderSource(unsigned int shader, int count, const char* const* string, const int* length) {
    (void)shader;
    (void)count;
    (void)string;
    (void)length;
}

void glCompileShader(unsigned int shader) {
    (void)shader;
}

void glAttachShader(unsigned int program, unsigned int shader) {
    (void)program;
    (void)shader;
}

void glLinkProgram(unsigned int program) {
    (void)program;
}

void glGetProgramiv(unsigned int program, unsigned int pname, int* params) {
    (void)program;
    (void)pname;
    if (params) *params = 1; // LINK_STATUS = true
}

void glGetShaderiv(unsigned int shader, unsigned int pname, int* params) {
    (void)shader;
    (void)pname;
    if (params) *params = 1; // COMPILE_STATUS = true
}

void glGetProgramInfoLog(unsigned int program, int bufSize, int* length, char* infoLog) {
    (void)program;
    (void)bufSize;
    (void)length;
    (void)infoLog;
}

void glGetShaderInfoLog(unsigned int shader, int bufSize, int* length, char* infoLog) {
    (void)shader;
    (void)bufSize;
    (void)length;
    (void)infoLog;
}

void glUseProgram(unsigned int program) {
    (void)program;
}

// Uniforms
int glGetUniformLocation(unsigned int program, const char* name) {
    (void)program;
    (void)name;
    return 0; // Return dummy location
}

void glUniform1i(int location, int v0) {
    (void)location;
    (void)v0;
}

void glUniform2i(int location, int v0, int v1) {
    (void)location;
    (void)v0;
    (void)v1;
}

void glUniform3i(int location, int v0, int v1, int v2) {
    (void)location;
    (void)v0;
    (void)v1;
    (void)v2;
}

void glUniform4i(int location, int v0, int v1, int v2, int v3) {
    (void)location;
    (void)v0;
    (void)v1;
    (void)v2;
    (void)v3;
}

void glUniform1f(int location, float v0) {
    (void)location;
    (void)v0;
}

void glUniform2f(int location, float v0, float v1) {
    (void)location;
    (void)v0;
    (void)v1;
}

void glUniform3f(int location, float v0, float v1, float v2) {
    (void)location;
    (void)v0;
    (void)v1;
    (void)v2;
}

void glUniform4f(int location, float v0, float v1, float v2, float v3) {
    (void)location;
    (void)v0;
    (void)v1;
    (void)v2;
    (void)v3;
}

void glUniformMatrix2fv(int location, int count, unsigned char transpose, const float* value) {
    (void)location;
    (void)count;
    (void)transpose;
    (void)value;
}

void glUniformMatrix3fv(int location, int count, unsigned char transpose, const float* value) {
    (void)location;
    (void)count;
    (void)transpose;
    (void)value;
}

void glUniformMatrix4fv(int location, int count, unsigned char transpose, const float* value) {
    (void)location;
    (void)count;
    (void)transpose;
    (void)value;
}

// Attributes
int glGetAttribLocation(unsigned int program, const char* name) {
    (void)program;
    (void)name;
    return 0;
}

void glVertexAttribPointer(unsigned int index, int size, unsigned int type, unsigned char normalized, int stride, const void* pointer) {
    (void)index;
    (void)size;
    (void)type;
    (void)normalized;
    (void)stride;
    (void)pointer;
}

void glEnableVertexAttribArray(unsigned int index) {
    (void)index;
}

void glDisableVertexAttribArray(unsigned int index) {
    (void)index;
}

void glVertexAttrib1f(unsigned int index, float x) {
    (void)index;
    (void)x;
}

void glVertexAttrib2f(unsigned int index, float x, float y) {
    (void)index;
    (void)x;
    (void)y;
}

void glVertexAttrib3f(unsigned int index, float x, float y, float z) {
    (void)index;
    (void)x;
    (void)y;
    (void)z;
}

void glVertexAttrib4f(unsigned int index, float x, float y, float z, float w) {
    (void)index;
    (void)x;
    (void)y;
    (void)z;
    (void)w;
}

// Buffer objects
void glGenBuffers(int n, unsigned int* buffers) {
    (void)n;
    if (buffers) *buffers = 1;
}

void glDeleteBuffers(int n, const unsigned int* buffers) {
    (void)n;
    (void)buffers;
}

void glBindBuffer(unsigned int target, unsigned int buffer) {
    (void)target;
    (void)buffer;
}

void glBufferData(unsigned int target, long size, const void* data, unsigned int usage) {
    (void)target;
    (void)size;
    (void)data;
    (void)usage;
}

void glBufferSubData(unsigned int target, long offset, long size, const void* data) {
    (void)target;
    (void)offset;
    (void)size;
    (void)data;
}

// Textures
void glGenTextures(int n, unsigned int* textures) {
    (void)n;
    if (textures) *textures = 1;
}

void glDeleteTextures(int n, const unsigned int* textures) {
    (void)n;
    (void)textures;
}

void glBindTexture(unsigned int target, unsigned int texture) {
    (void)target;
    (void)texture;
}

void glActiveTexture(unsigned int texture) {
    (void)texture;
}

void glTexImage2D(unsigned int target, int level, int internalformat, int width, int height, int border, unsigned int format, unsigned int type, const void* pixels) {
    (void)target;
    (void)level;
    (void)internalformat;
    (void)width;
    (void)height;
    (void)border;
    (void)format;
    (void)type;
    (void)pixels;
}

void glTexSubImage2D(unsigned int target, int level, int xoffset, int yoffset, int width, int height, unsigned int format, unsigned int type, const void* pixels) {
    (void)target;
    (void)level;
    (void)xoffset;
    (void)yoffset;
    (void)width;
    (void)height;
    (void)format;
    (void)type;
    (void)pixels;
}

void glTexParameteri(unsigned int target, unsigned int pname, int param) {
    (void)target;
    (void)pname;
    (void)param;
}

void glTexParameterf(unsigned int target, unsigned int pname, float param) {
    (void)target;
    (void)pname;
    (void)param;
}

void glGenerateMipmap(unsigned int target) {
    (void)target;
}

// Draw calls
void glDrawArrays(unsigned int mode, int first, int count) {
    (void)mode;
    (void)first;
    (void)count;
}

void glDrawElements(unsigned int mode, int count, unsigned int type, const void* indices) {
    (void)mode;
    (void)count;
    (void)type;
    (void)indices;
}

// State management
void glEnable(unsigned int cap) {
    (void)cap;
}

void glDisable(unsigned int cap) {
    (void)cap;
}

void glBlendFunc(unsigned int sfactor, unsigned int dfactor) {
    (void)sfactor;
    (void)dfactor;
}

void glBlendEquation(unsigned int mode) {
    (void)mode;
}

void glCullFace(unsigned int mode) {
    (void)mode;
}

void glFrontFace(unsigned int mode) {
    (void)mode;
}

void glDepthFunc(unsigned int func) {
    (void)func;
}

void glDepthMask(unsigned char flag) {
    (void)flag;
}

void glColorMask(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha) {
    (void)red;
    (void)green;
    (void)blue;
    (void)alpha;
}

// Clear
void glClear(unsigned int mask) {
    (void)mask;
}

void glClearColor(float red, float green, float blue, float alpha) {
    (void)red;
    (void)green;
    (void)blue;
    (void)alpha;
}

void glClearDepthf(float d) {
    (void)d;
}

void glClearStencil(int s) {
    (void)s;
}

// Viewport
void glViewport(int x, int y, int width, int height) {
    (void)x;
    (void)y;
    (void)width;
    (void)height;
}

// Scissor
void glScissor(int x, int y, int width, int height) {
    (void)x;
    (void)y;
    (void)width;
    (void)height;
}

// Error checking
unsigned int glGetError(void) {
    return 0; // GL_NO_ERROR
}

// Pixel storage
void glPixelStorei(unsigned int pname, int param) {
    (void)pname;
    (void)param;
}

// Read pixels
void glReadPixels(int x, int y, int width, int height, unsigned int format, unsigned int type, void* pixels) {
    (void)x;
    (void)y;
    (void)width;
    (void)height;
    (void)format;
    (void)type;
    (void)pixels;
}

// Framebuffer (minimal)
void glBindFramebuffer(unsigned int target, unsigned int framebuffer) {
    (void)target;
    (void)framebuffer;
}

void glFramebufferTexture2D(unsigned int target, unsigned int attachment, unsigned int textarget, unsigned int texture, int level) {
    (void)target;
    (void)attachment;
    (void)textarget;
    (void)texture;
    (void)level;
}

unsigned int glCheckFramebufferStatus(unsigned int target) {
    (void)target;
    return 0x8CD5; // GL_FRAMEBUFFER_COMPLETE
}

// ============================================================
// EGL Stubs (minimal)
// ============================================================

typedef void* EGLDisplay;
typedef void* EGLSurface;
typedef void* EGLContext;
typedef void* EGLConfig;
typedef int EGLint;

EGLDisplay eglGetDisplay(void* native_display) {
    (void)native_display;
    return (EGLDisplay)1;
}

EGLBoolean eglInitialize(EGLDisplay dpy, EGLint* major, EGLint* minor) {
    (void)dpy;
    if (major) *major = 1;
    if (minor) *minor = 4;
    return 1;
}

EGLBoolean eglTerminate(EGLDisplay dpy) {
    (void)dpy;
    return 1;
}

EGLBoolean eglChooseConfig(EGLDisplay dpy, const EGLint* attrib_list, EGLConfig* configs, EGLint config_size, EGLint* num_config) {
    (void)dpy;
    (void)attrib_list;
    (void)configs;
    (void)config_size;
    if (num_config) *num_config = 1;
    return 1;
}

EGLContext eglCreateContext(EGLDisplay dpy, EGLConfig config, EGLContext share_context, const EGLint* attrib_list) {
    (void)dpy;
    (void)config;
    (void)share_context;
    (void)attrib_list;
    return (EGLContext)1;
}

EGLBoolean eglDestroyContext(EGLDisplay dpy, EGLContext ctx) {
    (void)dpy;
    (void)ctx;
    return 1;
}

EGLSurface eglCreateWindowSurface(EGLDisplay dpy, EGLConfig config, void* native_window, const EGLint* attrib_list) {
    (void)dpy;
    (void)config;
    (void)native_window;
    (void)attrib_list;
    return (EGLSurface)1;
}

EGLBoolean eglDestroySurface(EGLDisplay dpy, EGLSurface surface) {
    (void)dpy;
    (void)surface;
    return 1;
}

EGLBoolean eglMakeCurrent(EGLDisplay dpy, EGLSurface draw, EGLSurface read, EGLContext ctx) {
    (void)dpy;
    (void)draw;
    (void)read;
    (void)ctx;
    return 1;
}

EGLBoolean eglSwapBuffers(EGLDisplay dpy, EGLSurface surface) {
    (void)dpy;
    (void)surface;
    return 1;
}

EGLBoolean eglSwapInterval(EGLDisplay dpy, EGLint interval) {
    (void)dpy;
    (void)interval;
    return 1;
}

const char* eglQueryString(EGLDisplay dpy, EGLint name) {
    (void)dpy;
    (void)name;
    return "";
}

EGLBoolean eglGetConfigAttrib(EGLDisplay dpy, EGLConfig config, EGLint attribute, EGLint* value) {
    (void)dpy;
    (void)config;
    (void)attribute;
    (void)value;
    return 1;
}

// ============================================================
// libkernel_sys Stubs
// ============================================================

int sceKernelGetProcessId(void) {
    return getpid();
}

int sceKernelGetProcessName(char* name, size_t size) {
    (void)name;
    (void)size;
    return 0;
}

// ============================================================
// SceLncUtil Stubs
// ============================================================

int sceLncUtilInit(void) {
    return 0;
}

int sceLncUtilTerm(void) {
    return 0;
}

// ============================================================
// SceFreeTypeOl Stubs
// ============================================================

int sceFreeTypeOlInit(void) {
    return 0;
}

int sceFreeTypeOlTerm(void) {
    return 0;
}

// ============================================================
// SceShellCoreUtil Stubs
// ============================================================

int sceShellCoreUtilInit(void) {
    return 0;
}

int sceShellCoreUtilTerm(void) {
    return 0;
}

// ============================================================
// ScePigletv2VSH Stubs
// ============================================================

int scePigletv2VSHInit(void) {
    return 0;
}

int scePigletv2VSHTerm(void) {
    return 0;
}

// ============================================================
// Thread entry/exit stubs (for -nostartfiles)
// ============================================================

// These are normally provided by crt1.o, crti.o, crtbegin.o, crtend.o, crtn.o
// With -nostartfiles, we need minimal implementations

// _init and _fini are called by the dynamic linker
void _init(void) {
    // Constructor functions would be called here
}

void _fini(void) {
    // Destructor functions would be called here
}

// Minimal entry point - normally in crt1.o
// We don't need to define _start since the PS4 uses a different entry mechanism
// for SELF files (handled by make_fself.py)
