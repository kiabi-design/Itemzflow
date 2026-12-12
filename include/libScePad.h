/*
 * Minimal libScePad.h stub for OpenOrbis toolchain
 * Provides controller input functions (different from orbisPad.h)
 */

#ifndef LIBSCEPAD_H
#define LIBSCEPAD_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Pad handle
typedef int ScePadHandle;

// Button definitions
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

// Aliases without BUTTON_ prefix (orbisPad.h style) for compatibility
#define SCE_PAD_SELECT        SCE_PAD_BUTTON_SELECT
#define SCE_PAD_L3            SCE_PAD_BUTTON_L3
#define SCE_PAD_R3            SCE_PAD_BUTTON_R3
#define SCE_PAD_START         SCE_PAD_BUTTON_START
#define SCE_PAD_UP            SCE_PAD_BUTTON_UP
#define SCE_PAD_RIGHT         SCE_PAD_BUTTON_RIGHT
#define SCE_PAD_DOWN          SCE_PAD_BUTTON_DOWN
#define SCE_PAD_LEFT          SCE_PAD_BUTTON_LEFT
#define SCE_PAD_L2            SCE_PAD_BUTTON_L2
#define SCE_PAD_R2            SCE_PAD_BUTTON_R2
#define SCE_PAD_L1            SCE_PAD_BUTTON_L1
#define SCE_PAD_R1            SCE_PAD_BUTTON_R1
#define SCE_PAD_TRIANGLE      SCE_PAD_BUTTON_TRIANGLE
#define SCE_PAD_CIRCLE        SCE_PAD_BUTTON_CIRCLE
#define SCE_PAD_CROSS         SCE_PAD_BUTTON_CROSS
#define SCE_PAD_SQUARE        SCE_PAD_BUTTON_SQUARE
#define SCE_PAD_PS            SCE_PAD_BUTTON_PS
#define SCE_PAD_OPTIONS       SCE_PAD_BUTTON_START

// Stick/button data structure
typedef struct {
    uint8_t lx;
    uint8_t ly;
    uint8_t rx;
    uint8_t ry;
    uint32_t buttons;
    uint8_t  lt;
    uint8_t  rt;
    uint8_t  reserved[2];
} ScePadData;

// Pad info
typedef struct {
    int connected;
    int bluetooth;
    int battery;
    int reserved[3];
} ScePadInfo;

// Pad initialization
int scePadInit(void);

// Pad termination
int scePadTerm(void);

// Open a pad handle
ScePadHandle scePadOpen(int port, int unk, int unk2, void* unk3);

// Close a pad handle
int scePadClose(ScePadHandle handle);

// Read pad data (3 args: port, data, count - standard PS4 libScePad API)
int scePadRead(int port, ScePadData* data, int count);

// Read pad state (newer API)
int scePadReadState(ScePadHandle handle, ScePadData* data);

// Set process privilege (for system button handling)
int scePadSetProcessPrivilege(int privilege);

// Get pad info
int scePadGetInfo(ScePadHandle handle, ScePadInfo* info);

// Set vibration
int scePadSetVibration(ScePadHandle handle, uint8_t small_motor, uint8_t large_motor);

#ifdef __cplusplus
}
#endif

#endif // LIBSCEPAD_H