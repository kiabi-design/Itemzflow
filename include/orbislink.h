/*
 * Minimal orbislink.h stub for OpenOrbis toolchain
 * Provides dynamic linking functionality
 */

#ifndef ORBISLINK_H
#define ORBISLINK_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Module handle
typedef void* OrbisLinkModule;

// Link functions
OrbisLinkModule orbisLinkLoad(const char* path, int flags);
int orbisLinkUnload(OrbisLinkModule module);
void* orbisLinkGetSymbol(OrbisLinkModule module, const char* symbol);
const char* orbisLinkGetError(void);

// Symbol resolution
typedef struct {
    const char* name;
    void* address;
} OrbisLinkSymbol;

int orbisLinkGetSymbols(OrbisLinkModule module, OrbisLinkSymbol** symbols, size_t* count);

#ifdef __cplusplus
}
#endif

#endif // ORBISLINK_H