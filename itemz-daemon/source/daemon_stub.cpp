/**
 * Minimal stub daemon for Itemzflow PS5 Fork
 * Provides a valid SELF that can be loaded as a daemon
 * without requiring complex kernel/FUSE/NFS/FTP functionality
 */

#include <libkernel.h>
#include <libSceSysmodule.h>
#include <libSceSystemService.h>
#include <libSceUserService.h>
#include <libScePad.h>
#include <libSceLncUtil.h>
#include <libScePthread.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>

// Minimal daemon loop - just keeps the daemon alive
void* daemon_loop(void* arg) {
    (void)arg;

    // Initialize pad for PS button detection
    SceUserServiceInitializeParams params;
    memset(&params, 0, sizeof(params));
    params.priority = 256;
    int userId = -1;
    sceUserServiceInitialize(&params);
    sceUserServiceGetForegroundUser(&userId);

    scePadInit();
    scePadSetProcessPrivilege(1);
    int pad = scePadOpen(userId, 0, 0, NULL);

    ScePadData data;
    sceLncUtilInitialize();

    LncAppParam param;
    param.sz = sizeof(LncAppParam);
    param.user_id = (uint32_t)userId;
    param.app_opt = 0;
    param.crash_report = 0;
    param.check_flag = 0; // SkipSystemUpdateCheck

    // Simple daemon loop - check for PS button to launch main app
    while (pad > 0) {
        scePadReadState(pad, &data);

        if (data.buttons & SCE_PAD_BUTTON_PS) {
            // Launch main app (ItemzCore.self)
            sceLncUtilLaunchApp("ITEM00001", NULL, &param);
        }

        sceKernelUsleep(15000); // 15ms sleep
    }

    return NULL;
}

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;

    // Load required modules
    sceSysmoduleLoadModule(SCE_SYSMODULE_INTERNAL_SYS_CORE);
    sceSysmoduleLoadModule(SCE_SYSMODULE_INTERNAL_SYSTEM_SERVICE);
    sceSysmoduleLoadModule(SCE_SYSMODULE_INTERNAL_USER_SERVICE);
    sceSysmoduleLoadModule(SCE_SYSMODULE_INTERNAL_PAD);
    sceSysmoduleLoadModule(SCE_SYSMODULE_INTERNAL_LNCUTIL);

    // Register as daemon
    sceSystemServiceRegisterDaemon();

    // Start daemon loop thread
    ScePthread thread;
    scePthreadCreate(&thread, NULL, daemon_loop, NULL, "daemon_loop_thread");

    // Main thread waits (daemon should not exit)
    scePthreadJoin(thread, NULL);

    return sceSystemServiceLoadExec("exit", NULL);
}