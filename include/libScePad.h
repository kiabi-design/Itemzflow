/*
 * Minimal libScePad.h stub for OpenOrbis toolchain
 * Provides DualShock 4 / DualSense controller input functionality
 */

#ifndef LIB_SCE_PAD_H
#define LIB_SCE_PAD_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Pad handle
typedef int ScePadHandle;

// Pad data structure
typedef struct ScePadData {
    uint32_t buttons;
    uint8_t lx;
    uint8_t ly;
    uint8_t rx;
    uint8_t ry;
    uint8_t lt;
    uint8_t rt;
    uint8_t reserved[6];
    uint64_t timestamp;
} ScePadData;

// Pad configuration
typedef struct OrbisPadConfig {
    int port;
    int unk1;
    int unk2;
    int unk3;
} OrbisPadConfig;

// Pad functions
int scePadInit(void);
void scePadFinish(void);

int scePadOpen(int port, int mode, int timeout, OrbisPadConfig* config);
int scePadClose(ScePadHandle handle);
int scePadRead(ScePadHandle handle, ScePadData* data, int count);

// Button bitmasks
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

// Aliases for common usage
#define SCE_PAD_BUTTON_UP_MASK       SCE_PAD_BUTTON_UP
#define SCE_PAD_BUTTON_DOWN_MASK     SCE_PAD_BUTTON_DOWN
#define SCE_PAD_BUTTON_LEFT_MASK     SCE_PAD_BUTTON_LEFT
#define SCE_PAD_BUTTON_RIGHT_MASK    SCE_PAD_BUTTON_RIGHT

// Additional pad functions
int scePadGetPortCount(void);
int scePadGetPortInfo(int port, int* state);
int scePadSetLightBar(ScePadHandle handle, uint8_t r, uint8_t g, uint8_t b);
int scePadSetVibration(ScePadHandle handle, uint8_t small_motor, uint8_t large_motor);

// Get pad configuration
OrbisPadConfig* scePadGetConf(void);
#define orbisPadGetConf scePadGetConf

// Shorthand aliases for common button names (without _BUTTON suffix)
#define SCE_PAD_CROSS       SCE_PAD_BUTTON_CROSS
#define SCE_PAD_CIRCLE      SCE_PAD_BUTTON_CIRCLE
#define SCE_PAD_TRIANGLE    SCE_PAD_BUTTON_TRIANGLE
#define SCE_PAD_SQUARE      SCE_PAD_BUTTON_SQUARE
#define SCE_PAD_UP          SCE_PAD_BUTTON_UP
#define SCE_PAD_DOWN        SCE_PAD_BUTTON_DOWN
#define SCE_PAD_LEFT        SCE_PAD_BUTTON_LEFT
#define SCE_PAD_RIGHT       SCE_PAD_BUTTON_RIGHT
#define SCE_PAD_L1          SCE_PAD_BUTTON_L1
#define SCE_PAD_R1          SCE_PAD_BUTTON_R1
#define SCE_PAD_L2          SCE_PAD_BUTTON_L2
#define SCE_PAD_R2          SCE_PAD_BUTTON_R2
#define SCE_PAD_L3          SCE_PAD_BUTTON_L3
#define SCE_PAD_R3          SCE_PAD_BUTTON_R3
#define SCE_PAD_OPTIONS     SCE_PAD_BUTTON_START
#define SCE_PAD_SELECT      SCE_PAD_BUTTON_SELECT
#define SCE_PAD_PS          SCE_PAD_BUTTON_PS
#define SCE_PAD_TOUCHPAD    SCE_PAD_BUTTON_TOUCHPAD

#ifdef __cplusplus
}
#endif

#endif // LIB_SCE_PAD_H