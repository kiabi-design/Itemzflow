/*
    PS5-style Tile Renderer for App Strip Header
    Selected tile: larger, white border, blue glow
    Inactive tiles: smaller, subtle border
    Also includes pill buttons, button prompts, and toast notifications
*/

#pragma once

#include "defines.h"
#include "GLES2_common.h"
#include "ps5_icons.h"

// Initialize PS5 tile/button system
void GLES2_PS5Tiles_Init(void);

// Cleanup PS5 tile/button system
void GLES2_PS5Tiles_Fini(void);

// Set tile data
void GLES2_PS5Tiles_SetTile(int index, int appIndex, const vec4& rect, const vec3& accent, GLuint iconTex);

// Update tile selection (animates scale)
void GLES2_PS5Tiles_Select(int index);

// Set tile hover state
void GLES2_PS5Tiles_Hover(int index, bool hover);

// Render app strip tiles
void GLES2_PS5Tiles_Render(int width, int height, int selectedIndex);

// Render pill button (Play, Options, etc.)
void GLES2_PS5PillButton_Render(const vec4& rect, const vec3& accent, bool hover, bool active, bool focused, const char* text);

// Render DualSense button prompt
void GLES2_PS5ButtonPrompt_Render(const vec4& rect, const vec3& glyphColor, GLuint glyphTexture, bool hover);

// Render toast notification
void GLES2_PS5Toast_Render(const vec4& rect, const vec3& iconColor, float progress);
