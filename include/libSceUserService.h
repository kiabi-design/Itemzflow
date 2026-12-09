#pragma once

#ifdef __cplusplus
extern "C" {
#endif

// User Service stubs for PS4 daemon
typedef struct SceUserServiceInitializeParams {
    int priority;
    int reserved[7];
} SceUserServiceInitializeParams;

int sceUserServiceInitialize(const SceUserServiceInitializeParams* params);
int sceUserServiceGetForegroundUser(int* userId);
int sceUserServiceGetLoginUserIdList(int* userIds, int* count);
int sceUserServiceTerminate(void);

#ifdef __cplusplus
}
#endif