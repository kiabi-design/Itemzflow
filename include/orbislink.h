/*
 * Minimal orbislink.h stub for OpenOrbis toolchain
 * Provides dynamic linking functions
 */

#ifndef ORBISLINK_H
#define ORBISLINK_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Module handle
typedef int SceModuleHandle;

// Load a module
int sceModuleLoad(const char* path, int flags, SceModuleHandle* handle);

// Start a loaded module
int sceModuleStart(SceModuleHandle handle, size_t arg_size, void* arg, int* status, void* options);

// Stop a module
int sceModuleStop(SceModuleHandle handle, size_t arg_size, void* arg, int* status, void* options);

// Unload a module
int sceModuleUnload(SceModuleHandle handle);

// Get symbol address from module
int sceModuleGetSymbol(SceModuleHandle handle, const char* symbol, void** out_ptr);

// Get module info
typedef struct {
    int unk0;
    int unk1;
    char name[256];
    void* base;
    size_t size;
} SceModuleInfo;

int sceModuleGetInfo(SceModuleHandle handle, SceModuleInfo* info);

#ifdef __cplusplus
}
#endif

#endif // ORBISLINK_H