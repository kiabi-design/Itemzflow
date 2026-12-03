/*
 * Minimal dialog.h stub for OpenOrbis toolchain
 * Provides system dialog functionality
 */

#ifndef DIALOG_H
#define DIALOG_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Dialog types
typedef enum {
    SCE_DIALOG_TYPE_ERROR = 0,
    SCE_DIALOG_TYPE_WARNING = 1,
    SCE_DIALOG_TYPE_INFO = 2,
    SCE_DIALOG_TYPE_CONFIRMATION = 3,
    SCE_DIALOG_TYPE_PROGRESS = 4,
    SCE_DIALOG_TYPE_TEXT_INPUT = 5,
    SCE_DIALOG_TYPE_SAVE_DATA = 6,
    SCE_DIALOG_TYPE_TROPHY = 7,
    SCE_DIALOG_TYPE_SHARE = 8,
    SCE_DIALOG_TYPE_KEYBOARD = 9,
    SCE_DIALOG_TYPE_IME = 10,
} SceDialogType;

// Dialog result
typedef enum {
    SCE_DIALOG_RESULT_OK = 0,
    SCE_DIALOG_RESULT_CANCEL = 1,
    SCE_DIALOG_RESULT_ERROR = -1,
} SceDialogResult;

// Dialog parameters
typedef struct {
    SceDialogType type;
    const char* message;
    const char* title;
    const char* button_ok;
    const char* button_cancel;
    char* input_buffer;
    size_t input_buffer_size;
    void* user_data;
} SceDialogParam;

// Dialog functions
int sceDialogInitialize(void);
void sceDialogTerminate(void);
int sceDialogOpen(const SceDialogParam* param, int* dialog_id);
int sceDialogClose(int dialog_id);
int sceDialogGetResult(int dialog_id, SceDialogResult* result);
int sceDialogUpdateProgress(int dialog_id, float progress);

// Keyboard/IME dialog
int sceDialogOpenKeyboard(const char* title, const char* initial_text, char* output_buffer, size_t buffer_size, int* dialog_id);
int sceDialogOpenIME(const char* title, const char* initial_text, char* output_buffer, size_t buffer_size, int* dialog_id);

#ifdef __cplusplus
}
#endif

#endif // DIALOG_H