/*
 * Minimal orbisPad.h stub for OpenOrbis toolchain
 * Provides controller input definitions
 */

#ifndef ORBISPAD_H
#define ORBISPAD_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Pad handle
typedef int ScePadHandle;

// Button definitions (bitmask)
#define SCE_PAD_BUTTON_SELECT        (1u << 0)
#define SCE_PAD_BUTTON_L3            (1u << 1)
#define SCE_PAD_BUTTON_R3            (1u << 2)
#define SCE_PAD_BUTTON_START         (1u << 3)
#define SCE_PAD_BUTTON_UP            (1u << 4)
#define SCE_PAD_BUTTON_RIGHT         (1u << 5)
#define SCE_PAD_BUTTON_DOWN          (1u << 6)
#define SCE_PAD_BUTTON_LEFT          (1u << 7)
#define SCE_PAD_BUTTON_L2            (1u << 8)
#define SCE_PAD_BUTTON_R2            (1u << 9)
#define SCE_PAD_BUTTON_L1            (1u << 10)
#define SCE_PAD_BUTTON_R1            (1u << 11)
#define SCE_PAD_BUTTON_TRIANGLE      (1u << 12)
#define SCE_PAD_BUTTON_CIRCLE        (1u << 13)
#define SCE_PAD_BUTTON_CROSS         (1u << 14)
#define SCE_PAD_BUTTON_SQUARE        (1u << 15)
#define SCE_PAD_BUTTON_PS            (1u << 16)
#define SCE_PAD_BUTTON_TOUCHPAD      (1u << 17)

// Alias for common buttons
#define SCE_PAD_BUTTON_UP_LEFT       (SCE_PAD_BUTTON_UP | SCE_PAD_BUTTON_LEFT)
#define SCE_PAD_BUTTON_UP_RIGHT      (SCE_PAD_BUTTON_UP | SCE_PAD_BUTTON_RIGHT)
#define SCE_PAD_BUTTON_DOWN_LEFT     (SCE_PAD_BUTTON_DOWN | SCE_PAD_BUTTON_LEFT)
#define SCE_PAD_BUTTON_DOWN_RIGHT    (SCE_PAD_BUTTON_DOWN | SCE_PAD_BUTTON_RIGHT)

// Stick/button data structure
typedef struct {
    uint8_t lx;          // Left stick X (0-255, 128=center)
    uint8_t ly;          // Left stick Y (0-255, 128=center)
    uint8_t rx;          // Right stick X (0-255, 128=center)
    uint8_t ry;          // Right stick Y (0-255, 128=center)
    uint32_t buttons;    // Button bitmask
    uint8_t  lt;         // Left trigger analog (0-255)
    uint8_t  rt;         // Right trigger analog (0-255)
    uint8_t  reserved[2];
} ScePadData;

// Pad info
typedef struct {
    int connected;
    int bluetooth;
    int battery;
    int reserved[3];
} ScePadInfo;

// Pad initialization (libScePad API)
int scePadInit(void);

// Pad termination
int scePadTerm(void);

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

// Open a pad handle
ScePadHandle scePadOpen(int port, int unk, int unk2, void* unk3);

// Close a pad handle
int scePadClose(ScePadHandle handle);

// Read pad data
int scePadRead(ScePadHandle handle, ScePadData* data);

// Get pad info
int scePadGetInfo(ScePadHandle handle, ScePadInfo* info);

// Set vibration
int scePadSetVibration(ScePadHandle handle, uint8_t small_motor, uint8_t large_motor);

#ifdef __cplusplus
}
#endif

#endif // ORBISPAD_H