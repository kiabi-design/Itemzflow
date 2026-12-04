/*
    PS5-style UI Implementation for Itemzflow
    Replaces the existing UI rendering with PS5-style design
*/

#include "ps5_ui.h"
#include "GLES2_ps5_background.h"
#include "GLES2_ps5_tiles.h"
#include "utils.h"
#include "log.h"
#include "libScePad.h"
#include <string.h>
#include <stdio.h>

// Global PS5 UI state
PS5UIState g_ps5UI = {0};

// App data for the strip (matching HTML concept)
struct PS5AppData {
    const char* id;
    const char* name;
    const char* welcome;
    const char* description;
    vec3 accentColor;
    vec3 glowColor;
    bool isUtility;
    PS5IconType iconType;
};

// Default apps matching the HTML concept
static const PS5AppData s_defaultApps[] = {
    {
        "STORE0001", "HB Store / PKG Zone", "Explore Homebrew Store",
        "Browse and download homebrew applications, utilities, and themes directly on your jailbroken PlayStation 4.",
        {0.23f, 0.51f, 0.96f}, {0.145f, 0.388f, 0.922f}, true, ICON_HB_STORE
    },
    {
        "APOL00004", "Apollo Save Tool", "Welcome Apollo Save Tool",
        "Manage, resign, decrypt and backup PlayStation 4 save game files directly on your console via USB or local storage.",
        {0.05f, 0.13f, 0.35f}, {0.918f, 0.702f, 0.031f}, true, ICON_APOLLO
    },
    {
        "BREW00003", "PS4 Cheats Manager", "GoldHEN Cheats & Patches",
        "Update and toggle GoldHEN cheat files, 60FPS patches, and resolution mods for your installed PS4 games.",
        {0.2f, 0.2f, 0.25f}, {0.58f, 0.64f, 0.72f}, false, ICON_CHEATS_MANAGER
    },
    {
        "RPI00001", "Remote Package Installer", "Remote PKG Server Ready",
        "Install .pkg files directly over your local network from PC or mobile without needing a USB drive.",
        {0.22f, 0.73f, 0.97f}, {0.22f, 0.73f, 0.97f}, true, ICON_REMOTE_PKG
    },
    {
        "XCLD0004", "XCloud4", "Cloud Gaming Client",
        "Stream cloud games and remote desktop sessions directly onto your PlayStation 4 screen with DualShock/DualSense support.",
        {0.1f, 0.15f, 0.2f}, {0.22f, 0.73f, 0.97f}, false, ICON_XCLOUD
    },
    {
        "DMP00002", "PS4 Dumper & FPKG Tool", "Game Backup Utility",
        "Dump installed disc or digital titles to external USB storage for creating personal backup packages.",
        {0.3f, 0.35f, 0.4f}, {0.58f, 0.64f, 0.72f}, false, ICON_DUMPER
    },
    {
        "EHPIT007", "EHPIT Homebrew", "EHPIT Utility Suite",
        "System diagnostics, temperature monitor, and custom payload launcher for PS4 firmware.",
        {0.6f, 0.45f, 0.08f}, {0.98f, 0.45f, 0.09f}, false, ICON_EHPIT
    },
    {
        "LIBR00000", "Game Library", "All Installed Apps (14)",
        "View your full collection of installed PS4 games, homebrew apps, and external HDD titles.",
        {0.2f, 0.2f, 0.25f}, {0.58f, 0.64f, 0.72f}, true, ICON_GAME_LIBRARY
    }
};

static const int s_defaultAppCount = sizeof(s_defaultApps) / sizeof(s_defaultApps[0]);

void PS5UI_Init(int width, int height) {
    log_info("Initializing PS5 UI system (%dx%d)", width, height);

    // Initialize background renderer
    GLES2_PS5Background_Init(width, height);

    // Initialize tile/button system
    GLES2_PS5Tiles_Init();

    // Set default state
    g_ps5UI.selectedAppIndex = 1;  // Apollo Save Tool (matches HTML concept)
    g_ps5UI.hoveredAppIndex = -1;
    g_ps5UI.appStripItemCount = s_defaultAppCount;
    g_ps5UI.currentView = PS5UIState::VIEW_GAMES;
    g_ps5UI.lastUpdateTime = 0.0;
    g_ps5UI.showButtonPrompts = true;

    // Initialize hero with default selected app
    const PS5AppData& app = s_defaultApps[g_ps5UI.selectedAppIndex];
    strncpy(g_ps5UI.hero.title, app.name, sizeof(g_ps5UI.hero.title) - 1);
    strncpy(g_ps5UI.hero.titleId, app.id, sizeof(g_ps5UI.hero.titleId) - 1);
    strncpy(g_ps5UI.hero.description, app.description, sizeof(g_ps5UI.hero.description) - 1);
    strncpy(g_ps5UI.hero.welcomeText, app.welcome, sizeof(g_ps5UI.hero.welcomeText) - 1);
    g_ps5UI.hero.accentColor = app.accentColor;
    g_ps5UI.hero.glowColor = app.glowColor;
    g_ps5UI.hero.isUtility = app.isUtility;
    g_ps5UI.hero.backdropTexture = 0;

    // Initialize storage info (placeholder)
    strncpy(g_ps5UI.storage.usbPath, "/mnt/usb0", sizeof(g_ps5UI.storage.usbPath) - 1);
    strncpy(g_ps5UI.storage.usbUsage, "36%", sizeof(g_ps5UI.storage.usbUsage) - 1);
    strncpy(g_ps5UI.storage.usbFree, "0.0GB / 0.1GB", sizeof(g_ps5UI.storage.usbFree) - 1);
    strncpy(g_ps5UI.storage.userPath, "/user", sizeof(g_ps5UI.storage.userPath) - 1);
    strncpy(g_ps5UI.storage.userUsage, "82%", sizeof(g_ps5UI.storage.userUsage) - 1);
    strncpy(g_ps5UI.storage.userFree, "694.6GB / 835.3GB", sizeof(g_ps5UI.storage.userFree) - 1);

    // Initialize toast
    g_ps5UI.toast.visible = false;
    g_ps5UI.toast.progress = 0.0f;
    g_ps5UI.toast.showTime = 0.0;
    g_ps5UI.toast.iconColor = {0.22f, 0.73f, 0.97f};

    // Initialize modal
    g_ps5UI.modal.searchOpen = false;
    g_ps5UI.modal.settingsOpen = false;
    g_ps5UI.modal.searchQuery[0] = '\0';
    g_ps5UI.modal.searchResultsCount = 0;
    g_ps5UI.modal.searchSelectedIndex = 0;

    // Setup app strip tiles
    int screenW = width;
    int screenH = height;
    int stripY = 80;  // Top position
    int tileSize = 70;  // Inactive tile size
    int selectedTileSize = 122;  // Selected tile size (matches HTML)
    int gap = 14;
    int startX = 40;

    for (int i = 0; i < s_defaultAppCount; i++) {
        const PS5AppData& app = s_defaultApps[i];
        bool isSelected = (i == g_ps5UI.selectedAppIndex);
        int size = isSelected ? selectedTileSize : tileSize;
        int y = stripY + (isSelected ? 0 : (selectedTileSize - tileSize) / 2);

        vec4 rect = { (float)startX, (float)y, (float)size, (float)size };
        GLES2_PS5Tiles_SetTile(i, i, rect, app.accentColor, 0);  // 0 = procedural icon
    }

    log_info("PS5 UI initialized with %d apps", s_defaultAppCount);
}

void PS5UI_Fini() {
    log_info("Shutting down PS5 UI system");
    GLES2_PS5Tiles_Fini();
    GLES2_PS5Background_Fini();
}

void PS5UI_Render(int width, int height, double deltaTime) {
    g_ps5UI.lastUpdateTime += deltaTime;

    // 1. Render dynamic PS5 background
    GLES2_PS5Background_Render(width, height);

    // 2. Render top header (Games/Media tabs, search, settings, avatar, clock, version)
    // This would use the existing font rendering system
    // For now, we'll render the app strip

    // 3. Render app strip (horizontal tile row)
    GLES2_PS5Tiles_Render(width, height, g_ps5UI.selectedAppIndex);

    // 4. Render hero section (selected app details)
    // This would render: title, title ID, play button, options button, description
    // Using existing font system + new pill button shader

    // 5. Render bottom bar (storage info + DualSense prompts)
    // Using existing font system + new button prompt shader

    // 6. Render toast notification if visible
    if (g_ps5UI.toast.visible) {
        // Animate toast progress
        double elapsed = g_ps5UI.lastUpdateTime - g_ps5UI.toast.showTime;
        if (elapsed < 0.3) {
            g_ps5UI.toast.progress = (float)(elapsed / 0.3);  // Slide in
        } else if (elapsed < 3.0) {
            g_ps5UI.toast.progress = 1.0f;  // Fully visible
        } else if (elapsed < 3.3) {
            g_ps5UI.toast.progress = 1.0f - (float)((elapsed - 3.0) / 0.3);  // Slide out
        } else {
            g_ps5UI.toast.visible = false;
            g_ps5UI.toast.progress = 0.0f;
        }

        if (g_ps5UI.toast.progress > 0.0f) {
            // Position: top-right
            int toastW = 400;
            int toastH = 80;
            int toastX = width - toastW - 24;
            int toastY = 24;
            vec4 toastRect = { (float)toastX, (float)toastY, (float)toastW, (float)toastH };
            GLES2_PS5Toast_Render(toastRect, g_ps5UI.toast.iconColor, g_ps5UI.toast.progress);
        }
    }

    // 7. Render modals if open
    if (g_ps5UI.modal.searchOpen || g_ps5UI.modal.settingsOpen) {
        // Render modal backdrop + content
        // Using existing font system + new shaders
    }
}

void PS5UI_HandleInput(int button, bool pressed) {
    if (!pressed) return;  // Only handle press events

    // Handle modal input first
    if (g_ps5UI.modal.searchOpen) {
        switch (button) {
            case SCE_PAD_CROSS:  // Select search result
                // TODO: Select search result
                break;
            case SCE_PAD_CIRCLE:  // Close search
            case SCE_PAD_TRIANGLE:
                PS5UI_CloseSearch();
                break;
            case SCE_PAD_UP:
                if (g_ps5UI.modal.searchSelectedIndex > 0) {
                    g_ps5UI.modal.searchSelectedIndex--;
                }
                break;
            case SCE_PAD_DOWN:
                if (g_ps5UI.modal.searchSelectedIndex < g_ps5UI.modal.searchResultsCount - 1) {
                    g_ps5UI.modal.searchSelectedIndex++;
                }
                break;
        }
        return;
    }

    if (g_ps5UI.modal.settingsOpen) {
        switch (button) {
            case SCE_PAD_CIRCLE:
            case SCE_PAD_OPTIONS:
                PS5UI_CloseSettings();
                break;
            case SCE_PAD_UP:
            case SCE_PAD_DOWN:
                // Navigate settings
                break;
            case SCE_PAD_CROSS:
                // Toggle setting
                break;
        }
        return;
    }

    // Main UI input
    switch (button) {
        case SCE_PAD_LEFT:
            PS5UI_PrevApp();
            break;
        case SCE_PAD_RIGHT:
            PS5UI_NextApp();
            break;
        case SCE_PAD_CROSS:
            // Launch selected app
            log_info("Launching app: %s", g_ps5UI.hero.title);
            // TODO: Call existing launch function
            break;
        case SCE_PAD_TRIANGLE:
            PS5UI_OpenSearch();
            break;
        case SCE_PAD_CIRCLE:
            // Reload apps
            log_info("Reloading apps");
            // TODO: Call existing reload function
            break;
        case SCE_PAD_OPTIONS:
            PS5UI_OpenSettings();
            break;
        case SCE_PAD_L1:
            // Switch to previous view (Games <-> Media)
            if (g_ps5UI.currentView == PS5UIState::VIEW_GAMES) {
                PS5UI_SwitchView(PS5UIState::VIEW_MEDIA);
            } else {
                PS5UI_SwitchView(PS5UIState::VIEW_GAMES);
            }
            break;
        case SCE_PAD_R1:
            // Switch to next view
            if (g_ps5UI.currentView == PS5UIState::VIEW_GAMES) {
                PS5UI_SwitchView(PS5UIState::VIEW_MEDIA);
            } else {
                PS5UI_SwitchView(PS5UIState::VIEW_GAMES);
            }
            break;
        case SCE_PAD_UP:
            // Navigate up (could open more options)
            break;
        case SCE_PAD_DOWN:
            // Navigate down (could show more details)
            break;
    }
}

void PS5UI_HandleAnalog(int stickX, int stickY) {
    // Analog stick navigation for app strip
    // Could implement smooth scrolling
}

void PS5UI_SelectApp(int index) {
    if (index < 0) index = s_defaultAppCount - 1;
    if (index >= s_defaultAppCount) index = 0;

    g_ps5UI.selectedAppIndex = index;
    GLES2_PS5Tiles_Select(index);

    // Update hero content
    const PS5AppData& app = s_defaultApps[index];
    PS5UI_UpdateHero(app.name, app.id, app.description, app.welcome,
                     app.accentColor, app.glowColor, app.isUtility);
}

void PS5UI_NextApp() {
    PS5UI_SelectApp(g_ps5UI.selectedAppIndex + 1);
}

void PS5UI_PrevApp() {
    PS5UI_SelectApp(g_ps5UI.selectedAppIndex - 1);
}

void PS5UI_SwitchView(PS5UIState::ViewMode view) {
    g_ps5UI.currentView = view;

    // Reset selection based on view
    if (view == PS5UIState::VIEW_GAMES) {
        PS5UI_SelectApp(1);  // Apollo Save Tool
    } else if (view == PS5UIState::VIEW_MEDIA) {
        // Find first media app (XCloud4 at index 4)
        PS5UI_SelectApp(4);
    }
}

void PS5UI_ShowToast(const char* title, const char* subtitle, const vec3& iconColor) {
    strncpy(g_ps5UI.toast.title, title, sizeof(g_ps5UI.toast.title) - 1);
    strncpy(g_ps5UI.toast.subtitle, subtitle, sizeof(g_ps5UI.toast.subtitle) - 1);
    g_ps5UI.toast.iconColor = iconColor;
    g_ps5UI.toast.visible = true;
    g_ps5UI.toast.progress = 0.0f;
    g_ps5UI.toast.showTime = g_ps5UI.lastUpdateTime;
}

void PS5UI_OpenSearch() {
    g_ps5UI.modal.searchOpen = true;
    g_ps5UI.modal.searchQuery[0] = '\0';
    g_ps5UI.modal.searchSelectedIndex = 0;
    // TODO: Populate search results
    g_ps5UI.modal.searchResultsCount = s_defaultAppCount;
}

void PS5UI_CloseSearch() {
    g_ps5UI.modal.searchOpen = false;
    g_ps5UI.modal.searchQuery[0] = '\0';
}

void PS5UI_OpenSettings() {
    g_ps5UI.modal.settingsOpen = true;
}

void PS5UI_CloseSettings() {
    g_ps5UI.modal.settingsOpen = false;
}

void PS5UI_UpdateSearchQuery(const char* query) {
    strncpy(g_ps5UI.modal.searchQuery, query, sizeof(g_ps5UI.modal.searchQuery) - 1);
    // TODO: Filter search results
}

void PS5UI_UpdateHero(const char* title, const char* titleId, const char* desc,
                      const char* welcome, const vec3& accent, const vec3& glow, bool isUtility) {
    strncpy(g_ps5UI.hero.title, title, sizeof(g_ps5UI.hero.title) - 1);
    strncpy(g_ps5UI.hero.titleId, titleId, sizeof(g_ps5UI.hero.titleId) - 1);
    strncpy(g_ps5UI.hero.description, desc, sizeof(g_ps5UI.hero.description) - 1);
    strncpy(g_ps5UI.hero.welcomeText, welcome, sizeof(g_ps5UI.hero.welcomeText) - 1);
    g_ps5UI.hero.accentColor = accent;
    g_ps5UI.hero.glowColor = glow;
    g_ps5UI.hero.isUtility = isUtility;
}

void PS5UI_UpdateStorage(const char* usbPath, const char* usbUsage, const char* usbFree,
                         const char* userPath, const char* userUsage, const char* userFree) {
    strncpy(g_ps5UI.storage.usbPath, usbPath, sizeof(g_ps5UI.storage.usbPath) - 1);
    strncpy(g_ps5UI.storage.usbUsage, usbUsage, sizeof(g_ps5UI.storage.usbUsage) - 1);
    strncpy(g_ps5UI.storage.usbFree, usbFree, sizeof(g_ps5UI.storage.usbFree) - 1);
    strncpy(g_ps5UI.storage.userPath, userPath, sizeof(g_ps5UI.storage.userPath) - 1);
    strncpy(g_ps5UI.storage.userUsage, userUsage, sizeof(g_ps5UI.storage.userUsage) - 1);
    strncpy(g_ps5UI.storage.userFree, userFree, sizeof(g_ps5UI.storage.userFree) - 1);
}

void PS5UI_SetButtonPromptsVisible(bool visible) {
    g_ps5UI.showButtonPrompts = visible;
}

void PS5UI_SetBackdropEnabled(bool enabled) {
    if (!enabled) {
        g_ps5UI.hero.backdropTexture = 0;
    }
}

void PS5UI_SetBackdropTexture(GLuint texture) {
    g_ps5UI.hero.backdropTexture = texture;
}

bool PS5UI_IsSearchOpen() {
    return g_ps5UI.modal.searchOpen;
}

bool PS5UI_IsSettingsOpen() {
    return g_ps5UI.modal.settingsOpen;
}

int PS5UI_GetSelectedAppIndex() {
    return g_ps5UI.selectedAppIndex;
}

PS5UIState::ViewMode PS5UI_GetCurrentView() {
    return g_ps5UI.currentView;
}