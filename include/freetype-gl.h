/*
 * Minimal freetype-gl replacement for OpenOrbis toolchain
 * Provides vector types and stubs for font rendering functions
 * Original freetype-gl: https://github.com/rougier/freetype-gl
 */

#ifndef FREETYPE_GL_H
#define FREETYPE_GL_H

#include <stddef.h>
#include <stdint.h>

// Vector types (matching freetype-gl definitions)
typedef struct { float x, y; } vec2;
typedef struct { float x, y, z; } vec3;
typedef struct { float x, y, z, w; } vec4;
typedef struct { int x, y; } ivec2;
typedef struct { int x, y, z, w; } ivec4;

// Vertex buffer opaque type
typedef struct vertex_buffer_t vertex_buffer_t;

// Font rendering types
typedef struct texture_font_t texture_font_t;

typedef struct texture_glyph_t {
    int offset_x;
    int offset_y;
    int width;
    int height;
    float s0, t0, s1, t1;
    float advance_x;
} texture_glyph_t;

// Vertex buffer functions
vertex_buffer_t* vertex_buffer_new(const char* format);
void vertex_buffer_delete(vertex_buffer_t* buffer);
void vertex_buffer_render(vertex_buffer_t* buffer, int mode);
void vertex_buffer_render_setup(vertex_buffer_t* buffer, int mode);
void vertex_buffer_render_item(vertex_buffer_t* buffer, int item);
void vertex_buffer_render_finish(vertex_buffer_t* buffer);
void vertex_buffer_push_back(vertex_buffer_t* buffer, const void* vertices, size_t vcount, const uint32_t* indices, size_t icount);

// Font functions (stubs - return NULL/0 for PS5 UI which uses procedural rendering)
texture_font_t* texture_font_new_from_file(void* atlas, const char* filename, float size);
void texture_font_delete(texture_font_t* font);
texture_glyph_t* texture_font_get_glyph(texture_font_t* font, const char* codepoint);
float texture_glyph_get_kerning(texture_glyph_t* glyph, const char* codepoint);

// Atlas type (for font)
typedef struct texture_atlas_t texture_atlas_t;
texture_atlas_t* texture_atlas_new(size_t width, size_t height, int depth);
void texture_atlas_delete(texture_atlas_t* atlas);

// Helper macros for vector initialization
#define VEC2(x, y) (vec2){(x), (y)}
#define VEC3(x, y, z) (vec3){(x), (y), (z)}
#define VEC4(x, y, z, w) (vec4){(x), (y), (z), (w)}
#define IVEC2(x, y) (ivec2){(x), (y)}
#define IVEC4(x, y, z, w) (ivec4){(x), (y), (z), (w)}

#endif // FREETYPE_GL_H