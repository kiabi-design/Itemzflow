/*
    PS5-style Dynamic Background Renderer Header
    Midnight blue with animated gradients, wave rings, and bokeh particles
*/

#pragma once

#include "defines.h"
#include "GLES2_common.h"

// Initialize PS5 background renderer
void GLES2_PS5Background_Init(int width, int height);

// Cleanup PS5 background renderer
void GLES2_PS5Background_Fini();

// Render PS5 dynamic background
void GLES2_PS5Background_Render(int width, int height);
