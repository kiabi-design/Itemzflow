/*
 * Minimal libSceLncUtil.h stub for OpenOrbis toolchain
 * Provides Live Area/Network Connectivity utility functions
 * Used by loader/daemon for launching apps
 */

#ifndef LIBSCELNCUTIL_H
#define LIBSCELNCUTIL_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// LncAppParam structure
typedef struct {
    size_t sz;
    int32_t user_id;
    int32_t app_opt;
    int32_t crash_report;
    int32_t check_flag;
} LncAppParam;

// Check flags
#define SkipSystemUpdateCheck 0x1

// Launch application
int sceLncUtilLaunchApp(const char* title_id, const char* argv, LncAppParam* param);

// Get application ID
uint32_t sceLncUtilGetAppId(const char* title_id);

#ifdef __cplusplus
}
#endif

#endif // LIBSCELNCUTIL_H