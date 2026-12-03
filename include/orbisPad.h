/*
 * Minimal orbisPad.h stub for OpenOrbis toolchain
 * Alternative name for libScePad functionality
 */

#ifndef ORBIS_PAD_H
#define ORBIS_PAD_H

#include <stddef.h>
#include <stdint.h>

// Include the main pad header
#include "libScePad.h"

#ifdef __cplusplus
extern "C" {
#endif

// Re-export types
typedef ScePadHandle OrbisPadHandle;
typedef ScePadData OrbisPadData;
typedef OrbisPadConfig OrbisPadConfig;

// Re-export functions
#define orbisPadInit scePadInit
#define orbisPadFinish scePadFinish
#define orbisPadOpen scePadOpen
#define orbisPadClose scePadClose
#define orbisPadRead scePadRead

#ifdef __cplusplus
}
#endif

#endif // ORBIS_PAD_H