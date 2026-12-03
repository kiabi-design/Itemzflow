/*
    PS5-style UI Integration for Itemzflow
    Main header to replace the existing UI rendering with PS5-style design
*/

#pragma once

#include "defines.h"
#include "GLES2_common.h"
#include "feature_classes.hpp"

// PS5 UI State
struct PS5UIState {
    // App strip (horizontal tile row)
    int selectedAppIndex;
    int hoveredAppIndex;
    int appStripItemCount;

    // Current view mode
    enum ViewMode {
        VIEW_GAMES = 0,
        VIEW_MEDIA = 1,
        VIEW_SETTINGS = 2,
        VIEW_SEARCH = 3
    } currentView;

    // Hero section (selected app details)
    struct HeroInfo {
        char title[64];
        char titleId[16];
        char description[256];
        char welcomeText[64];
        vec3 accentColor;
        vec3 glowColor;
        bool isUtility;
        GLuint backdropTexture;  // Full-screen game backdrop
    } hero;

    // Bottom bar
    struct StorageInfo {
        char usbPath[64];
        char usbUsage[32];
        char usbFree[32];
        char userPath[64];
        char userUsage[32];
        char userFree[32];
    } storage;

    // Toast notification
    struct Toast {
        bool visible;
        float progress;  // 0.0 - 1.0
        char title[64];
        char subtitle[128];
        vec3 iconColor;
        double showTime;
    } toast;

    // Modals
    struct Modal {
        bool searchOpen;
        bool settingsOpen;
        char searchQuery[64];
        int searchResultsCount;
        int searchSelectedIndex;
    } modal;

    // Animation time
    double lastUpdateTime;

    // DualSense button prompts visibility
    bool showButtonPrompts;
};

// Global PS5 UI state
extern PS5UIState g_ps5UI;

// Initialize PS5 UI system
void PS5UI_Init(int width, int height);

// Cleanup PS5 UI system
void PS5UI_Fini();

// Main render function - call this instead of the old GLES2 render functions
void PS5UI_Render(int width, int height, double deltaTime);

// Input handling
void PS5UI_HandleInput(int button, bool pressed);
void PS5UI_HandleAnalog(int stickX, int stickY);  // -128 to 127

// App selection
void PS5UI_SelectApp(int index);
void PS5UI_NextApp();
void PS5UI_PrevApp();

// View switching
void PS5UI_SwitchView(PS5UIState::ViewMode view);

// Toast notifications
void PS5UI_ShowToast(const char* title, const char* subtitle, const vec3& iconColor);

// Modal handling
void PS5UI_OpenSearch();
void PS5UI_CloseSearch();
void PS5UI_OpenSettings();
void PS5UI_CloseSettings();
void PS5UI_UpdateSearchQuery(const char* query);

// Hero content update
void PS5UI_UpdateHero(const char* title, const char* titleId, const char* desc,
                      const char* welcome, const vec3& accent, const vec3& glow, bool isUtility);

// Storage info update
void PS5UI_UpdateStorage(const char* usbPath, const char* usbUsage, const char* usbFree,
                         const char* userPath, const char* userUsage, const char* userFree);

// Button prompts
void PS5UI_SetButtonPromptsVisible(bool visible);

// Background settings
void PS5UI_SetBackdropEnabled(bool enabled);
void PS5UI_SetBackdropTexture(GLuint texture);

// Getters
bool PS5UI_IsSearchOpen();
bool PS5UI_IsSettingsOpen();
int PS5UI_GetSelectedAppIndex();
PS5UIState::ViewMode PS5UI_GetCurrentView();