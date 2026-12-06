/*
    PS5-style UI Implementation for Itemzflow
    Replaces the existing UI rendering with PS5-style design
*/

// Must include GLES2_common.h FIRST to get freetype-gl types (texture_font_t, vertex_buffer_t, mat4, vec2/3/4, etc.)
#include "GLES2_common.h"

#include "ps5_ui.h"
#include "ps5_icons.h"
#include "GLES2_ps5_background.h"
#include "GLES2_ps5_tiles.h"
#include "utils.h"
#include "log.h"
#include "libScePad.h"
#include <string.h>
#include <stdio.h>
#include <math.h>

// External freetype-gl state and functions (from GLES2_fonts.cpp / demo-font.cpp)
extern GLuint shader;
extern texture_atlas_t *atlas;
extern texture_font_t *titl_font;
extern texture_font_t *sub_font;
extern texture_font_t *main_font;
extern mat4 model, view, projection;
extern void ftgl_render_vbo(vertex_buffer_t *vbo, vec3 *offset);
extern void add_text(vertex_buffer_t *buffer, texture_font_t *font,
                     const char *text, vec4 *color, vec2 *pen);

// Global PS5 UI state definition
PS5UIState g_ps5UI;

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

// Button prompt icons and labels
static const PS5IconType s_buttonPrompts[] = {
    ICON_CROSS,     // Play Game
    ICON_TRIANGLE,  // Search
    ICON_CIRCLE,    // Reload Apps
    ICON_OPTIONS    // Settings
};
static const char* s_buttonPromptLabels[] = {
    "Play Game", "Search", "Reload Apps", "Settings"
};

// ============================================================================
// FREETYPE-GL TEXT RENDERING HELPERS
// ============================================================================

// Text rendering helper - uses freetype-gl's add_text function (matching demo-font.cpp)
// VBO format: "vertex:3f, tex_coord:2f, color:4f"
static void PS5UI_RenderText(const char* text, float x, float y, texture_font_t* font, vec4 color, int width, int height) {
    if (!text || !*text || !font) return;

    // Create temporary VBO for this text (freetype-gl format)
    vertex_buffer_t* textBuffer = vertex_buffer_new("vertex:3f, tex_coord:2f, color:4f");
    if (!textBuffer) return;

    vec2 pen = { x, y };
    vec4 col = color;

    // Add text to buffer using freetype-gl's add_text
    add_text(textBuffer, font, text, &col, &pen);

    // Set up orthographic projection for screen coordinates (origin top-left)
    mat4_set_orthographic(&projection, 0, width, height, 0, -1, 1);
    mat4_set_identity(&model);
    mat4_set_identity(&view);

    // Render using the freetype-gl shader
    vec3 offset = {0, 0, 0};
    ftgl_render_vbo(textBuffer, &offset);

    vertex_buffer_delete(textBuffer);
}

// Helper to measure text width using freetype-gl glyph metrics
static float PS5UI_MeasureTextWidth(const char* text, texture_font_t* font) {
    if (!text || !*text || !font) return 0.0f;
    float width = 0.0f;
    size_t len = strlen(text);
    for (size_t i = 0; i < len; ++i) {
        texture_glyph_t* glyph = texture_font_get_glyph(font, text + i);
        if (glyph != NULL) {
            float kerning = 0.0f;
            if (i > 0) {
                kerning = texture_glyph_get_kerning(glyph, text + i - 1);
            }
            width += kerning + glyph->advance_x;
        }
    }
    return width;
}

// Helper to get approximate text height (use fixed values per font size since texture_font_t is opaque)
static float PS5UI_GetTextHeight(texture_font_t* font) {
    if (!font) return 18.0f;
    // Since texture_font_t is opaque, use known font sizes:
    // titl_font = 32pt, sub_font = 25pt, main_font = 18pt
    if (font == titl_font) return 32.0f;
    if (font == sub_font) return 25.0f;
    return 18.0f; // main_font or default
}

// ============================================================================
// UI RENDERING FUNCTIONS
// ============================================================================

// Render top header: Games/Media tabs, Search icon, Settings icon, Avatar, Clock, Version
static void PS5UI_RenderHeader(int width, int height) {
    int screenW = width;
    int screenH = height;

    // --- Left: Games / Media Tabs ---
    float tabY = 24.0f;
    float tabX = 40.0f;
    float tabGap = 48.0f;

    // Games tab
    vec4 gamesColor = (g_ps5UI.currentView == PS5UIState::VIEW_GAMES) ?
        (vec4){1.0f, 1.0f, 1.0f, 1.0f} : (vec4){1.0f, 1.0f, 1.0f, 0.5f};
    PS5UI_RenderText("Games", tabX, tabY, titl_font, gamesColor, screenW, screenH);

    // Media tab
    float mediaX = tabX + PS5UI_MeasureTextWidth("Games", titl_font) + tabGap;
    vec4 mediaColor = (g_ps5UI.currentView == PS5UIState::VIEW_MEDIA) ?
        (vec4){1.0f, 1.0f, 1.0f, 1.0f} : (vec4){1.0f, 1.0f, 1.0f, 0.5f};
    PS5UI_RenderText("Media", mediaX, tabY, titl_font, mediaColor, screenW, screenH);

    // --- Right side: Search, Settings, Avatar, Clock, Version ---
    float rightX = screenW - 40.0f;

    // Version text (bottom-right)
    vec4 versionColor = {1.0f, 1.0f, 1.0f, 0.75f};
    PS5UI_RenderText("Itemzflow V1.8-V", rightX - PS5UI_MeasureTextWidth("Itemzflow V1.8-V", sub_font),
                     60.0f, sub_font, versionColor, screenW, screenH);
    vec4 modeColor = {1.0f, 1.0f, 1.0f, 0.55f};
    PS5UI_RenderText("PS4 Home Menu", rightX - PS5UI_MeasureTextWidth("PS4 Home Menu", main_font),
                     80.0f, main_font, modeColor, screenW, screenH);

    // Clock
    time_t now = time(NULL);
    struct tm* tm_info = localtime(&now);
    char clockBuf[16];
    snprintf(clockBuf, sizeof(clockBuf), "%02d:%02d", tm_info->tm_hour, tm_info->tm_min);
    vec4 clockColor = {1.0f, 1.0f, 1.0f, 0.95f};
    float clockW = PS5UI_MeasureTextWidth(clockBuf, titl_font);
    PS5UI_RenderText(clockBuf, rightX - clockW, 110.0f, titl_font, clockColor, screenW, screenH);
}

// Render hero section: Title, TitleID, Play button, Options button, Description
static void PS5UI_RenderHero(int width, int height) {
    int screenW = width;
    int screenH = height;

    const PS5AppData& app = s_defaultApps[g_ps5UI.selectedAppIndex];

    // Hero area starts below app strip
    float heroY = 220.0f;  // From top for 1080p
    float heroX = 60.0f;
    float maxWidth = 600.0f;

    // --- Title (large) ---
    vec4 titleColor = {1.0f, 1.0f, 1.0f, 1.0f};
    PS5UI_RenderText(g_ps5UI.hero.title, heroX, heroY, titl_font, titleColor, screenW, screenH);

    // --- Title ID (small, uppercase) ---
    float titleH = PS5UI_GetTextHeight(titl_font);
    vec4 tidColor = {1.0f, 1.0f, 1.0f, 0.75f};
    PS5UI_RenderText(g_ps5UI.hero.titleId, heroX, heroY + titleH + 8.0f, sub_font, tidColor, screenW, screenH);

    // --- Buttons: Play Game + Options ---
    float buttonY = heroY + titleH + 60.0f;
    float buttonX = heroX;

    // Play button (pill)
    const char* playText = app.isUtility ? "Open" : "Play Game";
    float playBtnW = 180.0f;
    float playBtnH = 48.0f;

    vec3 playAccent = { app.accentColor.r, app.accentColor.g, app.accentColor.b };
    vec4 pillRect = { buttonX, buttonY, playBtnW, playBtnH };

    // Render pill button background via shader (text rendered separately)
    GLES2_PS5PillButton_Render(pillRect, playAccent, false, false, false, playText);

    // Render button text centered
    float textW = PS5UI_MeasureTextWidth(playText, sub_font);
    float textH = PS5UI_GetTextHeight(sub_font);
    float textX = buttonX + (playBtnW - textW) * 0.5f;
    float textY = buttonY + (playBtnH - textH) * 0.5f;
    vec4 btnTextColor = {1.0f, 1.0f, 1.0f, 1.0f};
    PS5UI_RenderText(playText, textX, textY, sub_font, btnTextColor, screenW, screenH);

    // Options button (small pill with options icon)
    float optBtnSize = 48.0f;
    float optBtnX = buttonX + playBtnW + 12.0f;
    vec4 optRect = { optBtnX, buttonY, optBtnSize, optBtnSize };
    GLES2_PS5PillButton_Render(optRect, playAccent, false, false, false, "");

    // Render options icon on options button
    PS5IconParams optIconParams = {
        ICON_OPTIONS,
        { optBtnX + optBtnSize * 0.2f, buttonY + optBtnSize * 0.2f, optBtnSize * 0.6f, optBtnSize * 0.6f },
        {1.0f, 1.0f, 1.0f},
        false,
        0.0f
    };
    PS5Icons_Render(optIconParams);

    // --- Description ---
    float descY = buttonY + 60.0f;
    vec4 descColor = {1.0f, 1.0f, 1.0f, 0.70f};

    // Word-wrap description (simple implementation)
    const char* desc = g_ps5UI.hero.description;
    char currentLine[256] = "";
    float lineY = descY;
    float maxLineW = maxWidth;

    const char* word = desc;
    while (*word) {
        // Find next word
        const char* next = word;
        while (*next && *next != ' ') next++;
        int wordLen = next - word;

        strncat(currentLine, word, wordLen);
        float lineW = PS5UI_MeasureTextWidth(currentLine, main_font);

        if (lineW > maxLineW && currentLine[0] != word[0]) {
            // Render current line
            PS5UI_RenderText(currentLine, heroX, lineY, main_font, descColor, screenW, screenH);
            lineY += PS5UI_GetTextHeight(main_font) + 4.0f;
            strcpy(currentLine, "");
            strncat(currentLine, word, wordLen);
        } else if (lineW > maxLineW) {
            // Single word too long, render anyway
            PS5UI_RenderText(currentLine, heroX, lineY, main_font, descColor, screenW, screenH);
            lineY += PS5UI_GetTextHeight(main_font) + 4.0f;
            strcpy(currentLine, "");
        }

        if (*next == ' ') strncat(currentLine, " ", 1);
        word = next;
        if (*word == ' ') word++;
    }
    if (currentLine[0]) {
        PS5UI_RenderText(currentLine, heroX, lineY, main_font, descColor, screenW, screenH);
    }
}

// Render bottom bar: Storage info + DualSense button prompts
static void PS5UI_RenderBottomBar(int width, int height) {
    int screenW = width;
    int screenH = height;
    float bottomY = screenH - 40.0f;
    float leftX = 40.0f;

    // --- Storage Info (Left) ---
    vec4 storageLabelColor = {1.0f, 1.0f, 1.0f, 0.9f};
    PS5UI_RenderText("Storage", leftX, bottomY - 70.0f, sub_font, storageLabelColor, screenW, screenH);

    vec4 storageValColor = {1.0f, 1.0f, 1.0f, 0.6f};
    PS5UI_RenderText(g_ps5UI.storage.usbPath, leftX, bottomY - 45.0f, main_font, storageValColor, screenW, screenH);
    char usbInfo[128];
    snprintf(usbInfo, sizeof(usbInfo), "%s, %s", g_ps5UI.storage.usbUsage, g_ps5UI.storage.usbFree);
    PS5UI_RenderText(usbInfo, leftX, bottomY - 25.0f, main_font, storageValColor, screenW, screenH);

    PS5UI_RenderText(g_ps5UI.storage.userPath, leftX, bottomY - 5.0f, main_font, storageValColor, screenW, screenH);
    char userInfo[128];
    snprintf(userInfo, sizeof(userInfo), "%s, %s", g_ps5UI.storage.userUsage, g_ps5UI.storage.userFree);
    PS5UI_RenderText(userInfo, leftX, bottomY + 15.0f, main_font, storageValColor, screenW, screenH);

    // --- DualSense Button Prompts (Right) ---
    if (!g_ps5UI.showButtonPrompts) return;

    float rightX = screenW - 40.0f;
    float promptY = bottomY - 20.0f;
    float promptGap = 120.0f;
    int promptCount = 4;

    // Calculate total width
    float totalW = 0;
    for (int i = 0; i < promptCount; i++) {
        float labelW = PS5UI_MeasureTextWidth(s_buttonPromptLabels[i], main_font);
        totalW += 40.0f + 8.0f + labelW + promptGap;
    }
    totalW -= promptGap;

    float startX = rightX - totalW;
    float currX = startX;

    for (int i = 0; i < promptCount; i++) {
        // Render button glyph background via prompt shader
        vec4 glyphRect = { currX, promptY - 32.0f, 32.0f, 32.0f };
        vec3 glyphColor = { 0.04f, 0.09f, 0.22f };  // Dark blue for glyph
        GLES2_PS5ButtonPrompt_Render(glyphRect, glyphColor, 0, false);

        // Render icon on top using PS5Icons system
        PS5IconParams iconParams = {
            s_buttonPrompts[i],
            { currX + 4.0f, promptY - 28.0f, 24.0f, 24.0f },
            {1.0f, 1.0f, 1.0f},
            false,
            0.0f
        };
        PS5Icons_Render(iconParams);

        // Render label
        float labelW = PS5UI_MeasureTextWidth(s_buttonPromptLabels[i], main_font);
        float labelX = currX + 16.0f - labelW * 0.5f;
        vec4 labelColor = {1.0f, 1.0f, 1.0f, 0.9f};
        PS5UI_RenderText(s_buttonPromptLabels[i], labelX, promptY, main_font, labelColor, screenW, screenH);

        currX += 40.0f + 8.0f + labelW + promptGap;
    }
}

// Render toast notification
static void PS5UI_RenderToast(int width, int height) {
    if (!g_ps5UI.toast.visible || g_ps5UI.toast.progress <= 0.0f) return;

    int screenW = width;
    int screenH = height;

    int toastW = 400;
    int toastH = 80;
    int toastX = screenW - toastW - 24;
    int toastY = 24;
    vec4 toastRect = { (float)toastX, (float)toastY, (float)toastW, (float)toastH };

    // Render toast background via shader
    GLES2_PS5Toast_Render(toastRect, g_ps5UI.toast.iconColor, g_ps5UI.toast.progress);

    // Render toast text
    float textX = toastX + 60.0f;  // Offset for icon
    float textY = toastY + toastH - 20.0f;
    vec4 titleColor = {1.0f, 1.0f, 1.0f, 1.0f};
    vec4 subColor = {1.0f, 1.0f, 1.0f, 0.7f};

    PS5UI_RenderText(g_ps5UI.toast.title, textX, textY, sub_font, titleColor, screenW, screenH);
    PS5UI_RenderText(g_ps5UI.toast.subtitle, textX, textY + 22.0f, main_font, subColor, screenW, screenH);
}

// Render modal backdrop
static void PS5UI_RenderModalBackdrop(int width, int height) {
    // Semi-transparent dark overlay
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Use rect shader for full-screen quad
    static GLuint modalRectProg = 0;
    static GLuint modalRectVBO = 0;

    if (!modalRectProg) {
        const char* vertSrc =
            "attribute vec2 a_pos;\n"
            "void main() { gl_Position = vec4(a_pos, 0.0, 1.0); }\n";
        const char* fragSrc =
            "precision mediump float;\n"
            "void main() { gl_FragColor = vec4(0.0, 0.0, 0.0, 0.65); }\n";
        modalRectProg = ORBIS_CreateProgram(vertSrc, fragSrc);

        float verts[] = { -1,-1, 1,-1, -1,1, 1,1 };
        glGenBuffers(1, &modalRectVBO);
        glBindBuffer(GL_ARRAY_BUFFER, modalRectVBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(verts), verts, GL_STATIC_DRAW);
    }

    glUseProgram(modalRectProg);
    glBindBuffer(GL_ARRAY_BUFFER, modalRectVBO);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, 0);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    glDisableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glDisable(GL_BLEND);
}

// Render Search modal
static void PS5UI_RenderSearchModal(int width, int height) {
    if (!g_ps5UI.modal.searchOpen) return;

    PS5UI_RenderModalBackdrop(width, height);

    int screenW = width;
    int screenH = height;

    // Modal box
    float modalW = 500.0f;
    float modalH = 400.0f;
    float modalX = (screenW - modalW) * 0.5f;
    float modalY = (screenH - modalH) * 0.5f;

    // Title
    vec4 titleColor = {1.0f, 1.0f, 1.0f, 1.0f};
    PS5UI_RenderText("Search Installed Apps", modalX + 24.0f, modalY + 40.0f, titl_font, titleColor, screenW, screenH);

    // Search input box
    float inputY = modalY + modalH - 100.0f;
    vec4 inputTextColor = {1.0f, 1.0f, 1.0f, 1.0f};
    PS5UI_RenderText(g_ps5UI.modal.searchQuery[0] ? g_ps5UI.modal.searchQuery : "Type app name or Title ID...",
                     modalX + 32.0f, inputY, main_font,
                     g_ps5UI.modal.searchQuery[0] ? inputTextColor : (vec4){1.0f,1.0f,1.0f,0.45f},
                     screenW, screenH);

    // Results list
    float resultY = inputY - 50.0f;
    for (int i = 0; i < s_defaultAppCount && i < 8; i++) {
        const PS5AppData& app = s_defaultApps[i];
        bool isSelected = (i == g_ps5UI.modal.searchSelectedIndex);
        vec4 resultColor = isSelected ? (vec4){0.22f, 0.73f, 0.97f, 1.0f} : (vec4){1.0f, 1.0f, 1.0f, 0.9f};

        char resultLine[128];
        snprintf(resultLine, sizeof(resultLine), "%s  [%s]", app.name, app.id);
        PS5UI_RenderText(resultLine, modalX + 32.0f, resultY, main_font, resultColor, screenW, screenH);
        resultY += 36.0f;
    }

    // Close hint
    vec4 hintColor = {1.0f, 1.0f, 1.0f, 0.6f};
    PS5UI_RenderText("ESC / Circle to close  |  Cross to select", modalX + 24.0f, modalY + modalH - 30.0f, main_font, hintColor, screenW, screenH);
}

// Render Settings modal
static void PS5UI_RenderSettingsModal(int width, int height) {
    if (!g_ps5UI.modal.settingsOpen) return;

    PS5UI_RenderModalBackdrop(width, height);

    int screenW = width;
    int screenH = height;

    float modalW = 450.0f;
    float modalH = 350.0f;
    float modalX = (screenW - modalW) * 0.5f;
    float modalY = (screenH - modalH) * 0.5f;

    // Title
    vec4 titleColor = {1.0f, 1.0f, 1.0f, 1.0f};
    PS5UI_RenderText("Itemzflow PS5 Settings", modalX + 24.0f, modalY + 40.0f, titl_font, titleColor, screenW, screenH);

    // Settings items
    struct SettingItem {
        const char* label;
        bool enabled;
    };

    SettingItem settings[] = {
        { "Replace PS4 Home Menu (Daemon)", true },
        { "PS5 Ambient Sound & Clicks", true },
        { "Fullscreen Game Backdrop (pic1.png)", true }
    };
    int settingsCount = 3;

    float itemY = modalY + modalH - 100.0f;
    for (int i = 0; i < settingsCount; i++) {
        vec4 labelColor = {1.0f, 1.0f, 1.0f, 0.9f};
        PS5UI_RenderText(settings[i].label, modalX + 40.0f, itemY, main_font, labelColor, screenW, screenH);

        // Checkbox indicator
        const char* checkMark = settings[i].enabled ? "[X]" : "[ ]";
        vec4 checkColor = settings[i].enabled ? (vec4){0.22f, 0.73f, 0.97f, 1.0f} : (vec4){1.0f, 1.0f, 1.0f, 0.5f};
        float checkX = modalX + modalW - 80.0f;
        PS5UI_RenderText(checkMark, checkX, itemY, main_font, checkColor, screenW, screenH);

        itemY += 50.0f;
    }

    // Close hint
    vec4 hintColor = {1.0f, 1.0f, 1.0f, 0.6f};
    PS5UI_RenderText("Circle / Options to close  |  Cross to toggle", modalX + 24.0f, modalY + modalH - 30.0f, main_font, hintColor, screenW, screenH);
}

// ============================================================================
// MAIN RENDER FUNCTION
// ============================================================================

void PS5UI_Render(int width, int height, double deltaTime) {
    g_ps5UI.lastUpdateTime += deltaTime;

    // 1. Render dynamic PS5 background
    GLES2_PS5Background_Render(width, height);

    // 2. Render top header
    PS5UI_RenderHeader(width, height);

    // 3. Render app strip (horizontal tile row)
    GLES2_PS5Tiles_Render(width, height, g_ps5UI.selectedAppIndex);

    // 4. Render hero section (selected app details)
    PS5UI_RenderHero(width, height);

    // 5. Render bottom bar (storage info + DualSense prompts)
    PS5UI_RenderBottomBar(width, height);

    // 6. Render toast notification if visible
    PS5UI_RenderToast(width, height);

    // 7. Render modals if open (on top of everything)
    if (g_ps5UI.modal.searchOpen) {
        PS5UI_RenderSearchModal(width, height);
    }
    if (g_ps5UI.modal.settingsOpen) {
        PS5UI_RenderSettingsModal(width, height);
    }
}

// ============================================================================
// REST OF THE FUNCTIONS (unchanged from original)
// ============================================================================

void PS5UI_Init(int width, int height) {
    log_info("Initializing PS5 UI system (%dx%d)", width, height);

    // Initialize background renderer
    GLES2_PS5Background_Init(width, height);

    // Initialize tile/button system
    GLES2_PS5Tiles_Init();

    // Initialize fonts (freetype-gl) - use embedded font
    GLES2_fonts_from_ttf(NULL);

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

void PS5UI_HandleInput(int button, bool pressed) {
    if (!pressed) return;  // Only handle press events

    // Handle modal input first
    if (g_ps5UI.modal.searchOpen) {
        switch (button) {
            case SCE_PAD_CROSS:  // Select search result
                // Select the highlighted result
                if (g_ps5UI.modal.searchSelectedIndex >= 0 &&
                    g_ps5UI.modal.searchSelectedIndex < s_defaultAppCount) {
                    PS5UI_SelectApp(g_ps5UI.modal.searchSelectedIndex);
                }
                PS5UI_CloseSearch();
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
                // Navigate settings (not implemented fully)
                break;
            case SCE_PAD_CROSS:
                // Toggle setting (not implemented fully)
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