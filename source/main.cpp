/*
    Itemzflow PS5 Fork - Main Entry Point
    Modified to use PS5-style UI system

    Original: masterzorag && LM
    PS5 UI Fork: Based on HTML concept from ps5-ui-fork
*/

#include "defines.h"
#include "GLES2_common.h"
#include "utils.h"
#include "log.h"
#include "ps5_ui.h"
#include "libScePad.h"

#include <atomic>
#include <thread>
#include <signal.h>
#include <pthread.h>

extern "C" void standalone_main(void);

// Global state (from original)
double dt, u_t = 0;
int libcmi = -1;
OrbisGlConfig* GlConf;
OrbisPadConfig *confPad;
bool flag = true;
extern ThreadSafeVector<item_t> all_apps;
std::atomic_bool is_idle = false;

int selected_icon;
struct timeval t1, t2;

#define DELTA  (123) // dpad delta movement

static int (*jailbreak_me)(void) = NULL;

extern std::atomic_bool found_usb;
extern std::atomic_int inserted_disc;
std::atomic_bool reset_idle_timer = false;
extern bool is_connected_app;

extern "C" void standalone_main(void);

extern void* __stack_chk_guard;
std::atomic_bool is_disc_inserted = false;
std::atomic_int mins_played = MIN_STATUS_RESET;
std::atomic_long started_epoch = MIN_STATUS_RESET;
std::atomic_int AppVis = -1;

typedef struct UtiltiyPadConfig
{
    ScePadData padDataCurrent;
    ScePadData padDataLast;
} UtiltiyPadConfig;

std::atomic_bool is_inilized = false;

// Forward declarations for original functions
extern void GLES2_RenderFillRects_init(int width, int height);
extern void GLES2_RenderFillRects_fini(void);
extern void on_GLES2_Update1(double time);
extern void GLES2_Init_badge(void);
extern void GLES2_Render_badge(int idx, vec4* rect);
extern void GLES2_layout_init(int req_item_count, layout_t& l);
extern void fw_action_to_fm(int button);
extern void GLES2_render_filemanager(int unused);
extern void GLES2_render_queue(layout_t& l, int used);

// Main render loop - REPLACED with PS5 UI
void render_ps5_ui_loop(int width, int height) {
    // Initialize PS5 UI system
    PS5UI_Init(width, height);

    // Main loop
    while (flag) {
        // Update time
        gettimeofday(&t2, NULL);
        dt = (t2.tv_sec - t1.tv_sec) + (t2.tv_usec - t1.tv_usec) / 1000000.0;
        t1 = t2;
        u_t += dt;

        // Update GLES2 shaders time
        on_GLES2_Update1(u_t);

        // Handle input
        ScePadData pad;
        scePadRead(0, &pad, 1);

        // Check for button presses (edge detection)
        static ScePadData lastPad = {0};
        ScePadData pressed;
        pressed.buttons = pad.buttons & ~lastPad.buttons;
        pressed.lx = pad.lx;
        pressed.ly = pad.ly;
        pressed.rx = pad.rx;
        pressed.ry = pad.ry;
        lastPad = pad;

        // Handle digital buttons
        if (pressed.buttons) {
            PS5UI_HandleInput(pressed.buttons, true);
        }

        // Handle analog sticks
        if (pressed.lx != 0 || pressed.ly != 0) {
            PS5UI_HandleAnalog(pressed.lx, pressed.ly);
        }

        // Render PS5 UI
        PS5UI_Render(width, height, dt);

        // Swap buffers
        eglSwapBuffers(GlConf->display, GlConf->surface);

        // Small delay to prevent 100% CPU
        sceKernelUsleep(1000);
    }

    PS5UI_Fini();
}

// Original main entry - kept for compatibility
int main(int argc, char *argv[]) {
    log_info("Starting Itemzflow PS5 Fork");

    // Initialize PS4 systems
    // ... (original initialization code)

    // Initialize GLES2
    int width = 1920;
    int height = 1080;
    GLES2_RenderFillRects_init(width, height);
    GLES2_Init_badge();

    // Start PS5 UI render loop
    render_ps5_ui_loop(width, height);

    // Cleanup
    GLES2_RenderFillRects_fini();

    return 0;
}

// Standalone main for direct launch
extern "C" void standalone_main(void) {
    main(0, nullptr);
}