/*
    PS5-style App Icons for Itemzflow
    Programmatic vector icons matching the HTML concept
    Drawn using GLES2 primitives (rects, circles, lines)
*/

#pragma once

#include "GLES2_common.h"
#include "defines.h"

// Icon types for each app
enum PS5IconType {
    ICON_HB_STORE = 0,      // HB Store / PKG Zone - Shopping bag with PS
    ICON_APOLLO,            // Apollo Save Tool - Circular save icon
    ICON_CHEATS_MANAGER,    // PS4 Cheats Manager - Code brackets
    ICON_REMOTE_PKG,        // Remote Package Installer - Box with signal
    ICON_XCLOUD,            // XCloud4 - Gamepad with cloud
    ICON_DUMPER,            // PS4 Dumper & FPKG Tool - Disc cartridge
    ICON_EHPIT,             // EHPIT Homebrew - Text "EHPIT"
    ICON_GAME_LIBRARY,      // Game Library - Grid of squares
    ICON_SETTINGS,          // Settings - Gear
    ICON_SEARCH,            // Search - Magnifying glass

    // PS5 DualSense button glyphs
    ICON_CROSS,             // Cross button (confirm)
    ICON_CIRCLE,            // Circle button (cancel/back)
    ICON_TRIANGLE,          // Triangle button (search)
    ICON_SQUARE,            // Square button
    ICON_OPTIONS,           // Options button (settings)
    ICON_L1,                // L1 button
    ICON_R1,                // R1 button
    ICON_DPAD_UP,           // D-Pad Up
    ICON_DPAD_DOWN,         // D-Pad Down
    ICON_DPAD_LEFT,         // D-Pad Left
    ICON_DPAD_RIGHT,        // D-Pad Right

    ICON_COUNT
};

// Icon render parameters
struct PS5IconParams {
    PS5IconType type;
    vec4 rect;           // Drawing area in normalized coordinates
    vec3 accentColor;    // App-specific accent color
    bool isSelected;     // Larger, more detailed when selected
    float time;          // For animations
};

// Forward declarations
void PS5Icons_Init();
void PS5Icons_Render(const PS5IconParams& params);
void PS5Icons_Cleanup();

// Internal icon drawing functions
namespace PS5IconsInternal {
    void DrawHBStore(const vec4& rect, const vec3& accent, bool selected, float time);
    void DrawApollo(const vec4& rect, const vec3& accent, bool selected, float time);
    void DrawCheatsManager(const vec4& rect, const vec3& accent, bool selected, float time);
    void DrawRemotePKG(const vec4& rect, const vec3& accent, bool selected, float time);
    void DrawXCloud(const vec4& rect, const vec3& accent, bool selected, float time);
    void DrawDumper(const vec4& rect, const vec3& accent, bool selected, float time);
    void DrawEHPIT(const vec4& rect, const vec3& accent, bool selected, float time);
    void DrawGameLibrary(const vec4& rect, const vec3& accent, bool selected, float time);
    void DrawSettings(const vec4& rect, const vec3& accent, bool selected, float time);
    void DrawSearch(const vec4& rect, const vec3& accent, bool selected, float time);

    // PS5 DualSense Button Glyphs
    void DrawCross(const vec4& rect, const vec3& accent, bool selected, float time);
    void DrawCircle(const vec4& rect, const vec3& accent, bool selected, float time);
    void DrawTriangle(const vec4& rect, const vec3& accent, bool selected, float time);
    void DrawSquare(const vec4& rect, const vec3& accent, bool selected, float time);
    void DrawOptions(const vec4& rect, const vec3& accent, bool selected, float time);
    void DrawL1(const vec4& rect, const vec3& accent, bool selected, float time);
    void DrawR1(const vec4& rect, const vec3& accent, bool selected, float time);
    void DrawDpadUp(const vec4& rect, const vec3& accent, bool selected, float time);
    void DrawDpadDown(const vec4& rect, const vec3& accent, bool selected, float time);
    void DrawDpadLeft(const vec4& rect, const vec3& accent, bool selected, float time);
    void DrawDpadRight(const vec4& rect, const vec3& accent, bool selected, float time);

    // Helper primitives
    void DrawCircle(float cx, float cy, float r, const vec4& color, int segments = 32);
    void DrawCircleOutline(float cx, float cy, float r, float thickness, const vec4& color, int segments = 32);
    void DrawRoundedRect(const vec4& rect, float radius, const vec4& color);
    void DrawLine(float x1, float y1, float x2, float y2, float thickness, const vec4& color);
    void DrawPath(const vec2* points, int count, float thickness, const vec4& color, bool closed = false);
    void DrawTriangle(float x1, float y1, float x2, float y2, float x3, float y3, const vec4& color);
}