#pragma once

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

// ScePthread type - pthread_t for PS4
typedef uint32_t ScePthread;
typedef uint32_t ScePthreadAttr;
typedef uint32_t ScePthreadMutex;
typedef uint32_t ScePthreadCond;
typedef uint32_t ScePthreadKey;

// Pthread functions (mapped to POSIX pthreads)
int scePthreadCreate(ScePthread* thread, const ScePthreadAttr* attr, void* (*start_routine)(void*), void* arg, const char* name);
int scePthreadJoin(ScePthread thread, void** retval);
int scePthreadDetach(ScePthread thread);
ScePthread scePthreadSelf(void);
int scePthreadExit(void* retval);

int scePthreadMutexInit(ScePthreadMutex* mutex, const void* attr);
int scePthreadMutexLock(ScePthreadMutex* mutex);
int scePthreadMutexUnlock(ScePthreadMutex* mutex);
int scePthreadMutexDestroy(ScePthreadMutex* mutex);

int scePthreadCondInit(ScePthreadCond* cond, const void* attr);
int scePthreadCondWait(ScePthreadCond* cond, ScePthreadMutex* mutex);
int scePthreadCondSignal(ScePthreadCond* cond);
int scePthreadCondBroadcast(ScePthreadCond* cond);
int scePthreadCondDestroy(ScePthreadCond* cond);

int scePthreadKeyCreate(ScePthreadKey* key, void (*destructor)(void*));
int scePthreadKeyDelete(ScePthreadKey key);
void* scePthreadGetSpecific(ScePthreadKey key);
int scePthreadSetSpecific(ScePthreadKey key, const void* value);

int scePthreadAttrInit(ScePthreadAttr* attr);
int scePthreadAttrDestroy(ScePthreadAttr* attr);
int scePthreadAttrSetStackSize(ScePthreadAttr* attr, size_t stacksize);
int scePthreadAttrGetStackSize(const ScePthreadAttr* attr, size_t* stacksize);

#ifdef __cplusplus
}
#endif