#pragma once

#ifdef __cplusplus
extern "C" {
#endif

// System Service stubs for PS4 daemon
int sceSystemServiceRegisterDaemon(void);
int sceSystemServiceLoadExec(const char* path, const char* argv[]);
int sceSystemServiceHideSplashScreen(void);
int sceSystemServiceParamGetInt(int paramId, int* value);
int sceSystemServiceGetAppIdOfBigApp(void);
int sceSystemServiceGetAppIdOfMiniApp(void);
int sceSystemServiceUnloadExec(void);

#ifdef __cplusplus
}
#endif