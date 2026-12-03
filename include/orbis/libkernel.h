/*
 * Minimal orbis/libkernel.h stub for OpenOrbis toolchain
 * Provides kernel system call wrappers (orbis namespace)
 */

#ifndef ORBIS_LIBKERNEL_H
#define ORBIS_LIBKERNEL_H

#include <stddef.h>
#include <stdint.h>

// This is a separate header from libkernel.h to avoid recursive includes
// Re-export common kernel functions if needed

#ifdef __cplusplus
extern "C" {
#endif

// Additional orbis-specific kernel functions can be added here

#ifdef __cplusplus
}
#endif

#endif // ORBIS_LIBKERNEL_H