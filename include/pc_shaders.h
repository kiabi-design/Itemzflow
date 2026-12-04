#pragma once

// Minimal PC shaders header for non-ORBIS builds
// The actual shader binary data is in shaders.h for ORBIS builds
// This file provides stub declarations for PC builds

#ifndef HAVE_SHADER_COMPILER
extern const unsigned char coverflow_vs[];
extern const unsigned char coverflow_fs[];
extern const unsigned char ani_vs[];
extern const unsigned char ani_fs[];
extern const unsigned char rects_vs[];
extern const unsigned char rects_fs[];
extern const unsigned char icons_vs[];
extern const unsigned char icons_fs[];
extern const unsigned char font_vs[];
extern const unsigned char font_fs[];
extern const unsigned char p_fs[];
extern const unsigned char p_vs[];
#endif