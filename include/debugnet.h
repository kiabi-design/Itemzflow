/*
 * Minimal debugnet.h stub for OpenOrbis toolchain
 * Provides network debugging functionality
 */

#ifndef DEBUGNET_H
#define DEBUGNET_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// DebugNet initialization
int debugNetInit(const char* ip, int port, int log_level);
void debugNetFinish(void);

// Logging functions
void debugNetPrintf(int level, const char* format, ...);
void debugNetPrintfv(int level, const char* format, void* args);
void debugNetPuts(const char* str);
void debugNetPutsv(const char* str);

// Log levels
#define DEBUGNET_LOG_EMERG 0
#define DEBUGNET_LOG_ALERT 1
#define DEBUGNET_LOG_CRIT 2
#define DEBUGNET_LOG_ERR 3
#define DEBUGNET_LOG_WARNING 4
#define DEBUGNET_LOG_NOTICE 5
#define DEBUGNET_LOG_INFO 6
#define DEBUGNET_LOG_DEBUG 7

#ifdef __cplusplus
}
#endif

#endif // DEBUGNET_H