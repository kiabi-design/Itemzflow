/*
 * Minimal user_mem stub implementations for OpenOrbis toolchain
 */

#include "user_mem.h"
#include "log.h"
#include <stdlib.h>

void* sceUserMemMalloc(size_t size, int alignment) {
    log_debug("sceUserMemMalloc called: size=%zu, alignment=%d (stub)", size, alignment);
    (void)alignment;
    return malloc(size);
}

void* sceUserMemRealloc(void* ptr, size_t size, int alignment) {
    log_debug("sceUserMemRealloc called: ptr=%p, size=%zu, alignment=%d (stub)", ptr, size, alignment);
    (void)alignment;
    return realloc(ptr, size);
}

void sceUserMemFree(void* ptr) {
    log_debug("sceUserMemFree called: ptr=%p (stub)", ptr);
    free(ptr);
}

int sceUserMemGetInfo(SceUserMemInfo* info) {
    log_debug("sceUserMemGetInfo called (stub)");
    if (info) {
        info->totalSize = 1024 * 1024 * 1024; // 1GB
        info->freeSize = 512 * 1024 * 1024;   // 512MB
        info->usedSize = 512 * 1024 * 1024;   // 512MB
    }
    return 0;
}