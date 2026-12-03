/*
 * Minimal user_mem.h stub for OpenOrbis toolchain
 * Provides basic user memory management declarations
 * Original PS4 SDK header: sceUserMem.h / user_mem.h
 */

#ifndef USER_MEM_H
#define USER_MEM_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Memory allocation functions (stubs)
void* sceUserMemMalloc(size_t size, int alignment);
void* sceUserMemRealloc(void* ptr, size_t size, int alignment);
void sceUserMemFree(void* ptr);

// Memory info structure
typedef struct SceUserMemInfo {
    size_t totalSize;
    size_t freeSize;
    size_t usedSize;
} SceUserMemInfo;

// Get memory info (stub)
int sceUserMemGetInfo(SceUserMemInfo* info);

#ifdef __cplusplus
}
#endif

#endif // USER_MEM_H