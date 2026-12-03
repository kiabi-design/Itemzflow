/*
 * Minimal ps4sdk.h stub for OpenOrbis toolchain
 * Provides common PS4 SDK types and macros
 */

#ifndef PS4SDK_H
#define PS4SDK_H

#include <stddef.h>
#include <stdint.h>

// Common PS4 SDK types
typedef int32_t SceInt32;
typedef uint32_t SceUInt32;
typedef int64_t SceInt64;
typedef uint64_t SceUInt64;
typedef int SceBool;
typedef void* SceUID;
typedef uint64_t SceKernelTimeval;
typedef uint64_t SceKernelSysClock;

// Common macros
#define SCE_OK 0
#define SCE_ERROR -1
#define SCE_KERNEL_PRIO_FIFO_DEFAULT 0x10000100
#define SCE_KERNEL_PRIO_FIFO_HIGHEST 0x10000000

// Thread priorities
#define SCE_KERNEL_THREAD_PRIO_DEFAULT 0x10000100
#define SCE_KERNEL_THREAD_PRIO_HIGHEST 0x10000000
#define SCE_KERNEL_THREAD_PRIO_LOWEST 0x10000200

// Memory protection
#define SCE_KERNEL_MEMPROT_READ 0x1
#define SCE_KERNEL_MEMPROT_WRITE 0x2
#define SCE_KERNEL_MEMPROT_EXEC 0x4

// Module info
typedef struct SceKernelModuleInfo {
    SceUInt32 size;
    SceUInt32 attributes;
    char name[256];
    char path[256];
    SceUInt64 base;
    SceUInt64 end;
    SceUInt32 entry;
    SceUInt32 gp;
    SceUInt32 bss_start;
    SceUInt32 bss_end;
} SceKernelModuleInfo;

// Process info
typedef struct SceKernelProcessInfo {
    SceUInt32 size;
    SceInt32 pid;
    char name[256];
    char path[256];
    SceUInt64 base;
    SceUInt64 end;
} SceKernelProcessInfo;

#endif // PS4SDK_H