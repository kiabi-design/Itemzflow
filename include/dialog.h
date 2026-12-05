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

// Message Dialog functions (sceMsgDialog*)
typedef struct {
    int unk0;
    int unk1;
    const char* message;
    const char* title;
    int button_type;
    int unk2;
    void* user_data;
} SceMsgDialogParam;

typedef enum {
    SCE_MSG_DIALOG_BUTTON_TYPE_OK = 0,
    SCE_MSG_DIALOG_BUTTON_TYPE_YESNO = 1,
    SCE_MSG_DIALOG_BUTTON_TYPE_OK_CANCEL = 2,
    SCE_MSG_DIALOG_BUTTON_TYPE_PROGRESSBAR = 3,
} SceMsgDialogButtonType;

typedef enum {
    SCE_MSG_DIALOG_PROGRESSBAR_TARGET_BAR0 = 0,
    SCE_MSG_DIALOG_PROGRESSBAR_TARGET_BAR1 = 1,
} SceMsgDialogProgressBarTarget;

// Common Dialog functions
int sceCommonDialogInitialize(void);
void sceCommonDialogTerminate(void);

// Dialog functions (sceDialog*)
int sceDialogInitialize(void);
void sceDialogTerminate(void);
int sceDialogOpen(const SceDialogParam* param, int* dialog_id);
int sceDialogClose(int dialog_id);
int sceDialogGetResult(int dialog_id, SceDialogResult* result);
int sceDialogUpdateProgress(int dialog_id, float progress);

// Keyboard/IME dialog
int sceDialogOpenKeyboard(const char* title, const char* initial_text, char* output_buffer, size_t buffer_size, int* dialog_id);
int sceDialogOpenIME(const char* title, const char* initial_text, char* output_buffer, size_t buffer_size, int* dialog_id);

// ============================================================
// IME Dialog (On-screen Keyboard) - Orbis types used by Itemzflow
// ============================================================

// IME Dialog types
typedef enum {
    ORBIS_IME_TYPE_BASIC_LATIN = 0,
    ORBIS_IME_TYPE_URL = 1,
    ORBIS_IME_TYPE_MAIL = 2,
    ORBIS_IME_TYPE_NUMBER = 3,
    ORBIS_IME_TYPE_PASSWORD = 4,
} OrbisImeType;

// IME Dialog enter label types
typedef enum {
    ORBIS_IME_ENTER_LABEL_DEFAULT = 0,
    ORBIS_IME_ENTER_LABEL_SEND = 1,
    ORBIS_IME_ENTER_LABEL_SEARCH = 2,
    ORBIS_IME_ENTER_LABEL_GO = 3,
    ORBIS_IME_ENTER_LABEL_DONE = 4,
    ORBIS_IME_ENTER_LABEL_NEXT = 5,
} OrbisImeEnterLabel;

// IME Dialog status
typedef enum {
    ORBIS_IME_DIALOG_STATUS_NONE = 0,
    ORBIS_IME_DIALOG_STATUS_RUNNING = 1,
    ORBIS_IME_DIALOG_STATUS_FINISHED = 2,
} OrbisImeDialogStatus;

// IME Dialog end status
typedef enum {
    ORBIS_IME_DIALOG_END_STATUS_OK = 0,
    ORBIS_IME_DIALOG_END_STATUS_USER_CANCELED = 1,
    ORBIS_IME_DIALOG_END_STATUS_ABORTED = 2,
} OrbisImeDialogEndStatus;

// IME Dialog parameter structure
typedef struct {
    int size;
    int unk0;
    int unk1;
    int unk2;
    int maxTextLength;
    wchar_t* inputTextBuffer;
    const wchar_t* title;
    int userId;
    OrbisImeType type;
    OrbisImeEnterLabel enterLabel;
    int unk3;
    int unk4;
    int unk5;
    void* userData;
} OrbisImeDialogParam;

// IME Dialog result structure
typedef struct {
    int size;
    int unk0;
    int endstatus;
    int unk1;
    int unk2;
} OrbisImeDialogResult;

// IME Dialog functions
int sceImeDialogInit(const OrbisImeDialogParam* param, void* unk);
int sceImeDialogGetStatus(void);
int sceImeDialogGetResult(OrbisImeDialogResult* result);
int sceImeDialogTerm(void);
void OrbisImeDialogParamInitialize(OrbisImeDialogParam* param);

// ============================================================
// Message Dialog - Orbis types used by Itemzflow (sceMsgDialog*)
// ============================================================

// Message Dialog modes
typedef enum {
    ORBIS_MSG_DIALOG_MODE_USER_MSG = 0,
    ORBIS_MSG_DIALOG_MODE_ERROR = 1,
    ORBIS_MSG_DIALOG_MODE_PROGRESS_BAR = 2,
    ORBIS_MSG_DIALOG_MODE_PASSWORD = 3,
} OrbisMsgDialogMode;

// Message Dialog button types
typedef enum {
    ORBIS_MSG_DIALOG_BUTTON_TYPE_OK = 0,
    ORBIS_MSG_DIALOG_BUTTON_TYPE_YESNO = 1,
    ORBIS_MSG_DIALOG_BUTTON_TYPE_OK_CANCEL = 2,
    ORBIS_MSG_DIALOG_BUTTON_TYPE_NONE = 3,
    ORBIS_MSG_DIALOG_BUTTON_TYPE_WAIT = 4,
    ORBIS_MSG_DIALOG_BUTTON_TYPE_2BUTTONS = 5,
} OrbisMsgDialogButtonType;

// Message Dialog progress bar types
typedef enum {
    ORBIS_MSG_DIALOG_PROGRESSBAR_TYPE_PERCENTAGE = 0,
    ORBIS_MSG_DIALOG_PROGRESSBAR_TYPE_NONE = 1,
} OrbisMsgDialogProgressBarType;

// Message Dialog status
typedef enum {
    ORBIS_COMMON_DIALOG_STATUS_NONE = 0,
    ORBIS_COMMON_DIALOG_STATUS_RUNNING = 1,
    ORBIS_COMMON_DIALOG_STATUS_FINISHED = 2,
} OrbisCommonDialogStatus;

// Message Dialog result
typedef struct {
    int buttonId;
    int unk0;
    int unk1;
    int unk2;
    int unk3;
} OrbisMsgDialogResult;

// Message Dialog progress bar parameter structure
typedef struct {
    int size;
    int unk0;
    OrbisMsgDialogProgressBarType barType;
    const char* msg;
    int unk1;
    int unk2;
} OrbisMsgDialogProgressBarParam;

// Message Dialog buttons parameter structure
typedef struct {
    int size;
    int unk0;
    int buttonCount;
    const char** buttonLabels;
    int defaultButton;
    int unk1;
    int unk2;
    const char* msg1;  // Used by utils.cpp
    const char* msg2;  // Used by utils.cpp
} OrbisMsgDialogButtonsParam;

// Message Dialog user message parameter structure
typedef struct {
    int size;
    int unk0;
    const char* msg;
    int buttonType;
    int unk1;
    int unk2;
    OrbisMsgDialogButtonsParam* buttonsParam;  // Used by utils.cpp
} OrbisMsgDialogUserMessageParam;

// Message Dialog parameter structure
typedef struct {
    int size;
    int unk0;
    int unk1;
    OrbisMsgDialogMode mode;
    const char* message;
    const char* title;
    int buttonType;
    int unk2;
    void* userData;
    OrbisMsgDialogProgressBarParam* progBarParam;
    OrbisMsgDialogUserMessageParam* userMsgParam;
} OrbisMsgDialogParam;

// Message Dialog functions
int sceMsgDialogInitialize(void);
void sceMsgDialogTerminate(void);
int sceMsgDialogOpen(const OrbisMsgDialogParam* param);
int sceMsgDialogClose(void);
OrbisCommonDialogStatus sceMsgDialogUpdateStatus(void);
int sceMsgDialogGetResult(OrbisMsgDialogResult* result);
int sceMsgDialogProgressBarSetValue(int target, int value);
int sceMsgDialogProgressBarSetMsg(int target, const char* msg);
void OrbisMsgDialogParamInitialize(OrbisMsgDialogParam* param);

#ifdef __cplusplus
}
#endif

#endif // DIALOG_H