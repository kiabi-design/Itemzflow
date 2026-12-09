#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// LncUtil stubs for PS4 daemon
#define SCE_LNC_UTIL_ERROR_ALREADY_RUNNING 0x80010001
#define SCE_LNC_UTIL_ERROR_ALREADY_RUNNING_SUSPEND_NEEDED 0x80010002
#define SCE_LNC_UTIL_ERROR_ALREADY_RUNNING_KILL_NEEDED 0x80010003

typedef struct LncAppParam {
    uint32_t sz;
    uint32_t user_id;
    uint32_t app_opt;
    uint64_t crash_report;
    uint32_t check_flag;
} LncAppParam;

int sceLncUtilInitialize(void);
int sceLncUtilLaunchApp(const char* titleId, const char* argv[], LncAppParam* param);
int sceLncUtilGetAppId(const char* titleId);
int sceLncUtilGetAppTitleId(int appId, char* titleId);

#ifdef __cplusplus
}
#endif