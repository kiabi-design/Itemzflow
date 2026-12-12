/*
 * Minimal orbisPad.h stub for OpenOrbis toolchain
 * Provides OrbisPadConfig and orbisPad API (not in libScePad.h)
 */

#ifndef ORBISPAD_H
#define ORBISPAD_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// OrbisPadConfig structure (used by itemzcore_init.cpp and ps4_stubs.cpp)
typedef struct OrbisPadConfig {
    int port;
    int unk1;
    int unk2;
    int unk3;
} OrbisPadConfig;

// OrbisPad API (used by itemzcore_init.cpp)
int orbisPadInit(void);
struct OrbisPadConfig* orbisPadGetConf(void);

#ifdef __cplusplus
}
#endif

#endif // ORBISPAD_H