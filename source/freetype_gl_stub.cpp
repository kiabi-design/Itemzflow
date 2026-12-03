/*
 * Minimal freetype-gl stub implementations for OpenOrbis toolchain
 * These stubs allow linking when freetype-gl library is not available
 * The PS5 UI uses procedural rendering and doesn't need font rendering
 */

#include "freetype-gl.h"
#include "log.h"
#include <stddef.h>
#include <stdint.h>

vertex_buffer_t* vertex_buffer_new(const char* format) {
    log_debug("vertex_buffer_new called with format: %s (stub)", format ? format : "NULL");
    return NULL;
}

void vertex_buffer_delete(vertex_buffer_t* buffer) {
    log_debug("vertex_buffer_delete called (stub)");
    (void)buffer;
}

void vertex_buffer_render(vertex_buffer_t* buffer, int mode) {
    log_debug("vertex_buffer_render called (stub)");
    (void)buffer;
    (void)mode;
}

void vertex_buffer_render_setup(vertex_buffer_t* buffer, int mode) {
    log_debug("vertex_buffer_render_setup called (stub)");
    (void)buffer;
    (void)mode;
}

void vertex_buffer_render_item(vertex_buffer_t* buffer, int item) {
    log_debug("vertex_buffer_render_item called (stub)");
    (void)buffer;
    (void)item;
}

void vertex_buffer_render_finish(vertex_buffer_t* buffer) {
    log_debug("vertex_buffer_render_finish called (stub)");
    (void)buffer;
}

void vertex_buffer_push_back(vertex_buffer_t* buffer, const void* vertices, size_t vcount, const uint32_t* indices, size_t icount) {
    log_debug("vertex_buffer_push_back called (stub)");
    (void)buffer;
    (void)vertices;
    (void)vcount;
    (void)indices;
    (void)icount;
}

texture_font_t* texture_font_new_from_file(void* atlas, const char* filename, float size) {
    log_debug("texture_font_new_from_file called with %s (stub)", filename ? filename : "NULL");
    (void)atlas;
    (void)size;
    return NULL;
}

void texture_font_delete(texture_font_t* font) {
    log_debug("texture_font_delete called (stub)");
    (void)font;
}

texture_glyph_t* texture_font_get_glyph(texture_font_t* font, const char* codepoint) {
    log_debug("texture_font_get_glyph called (stub)");
    (void)font;
    (void)codepoint;
    return NULL;
}

float texture_glyph_get_kerning(texture_glyph_t* glyph, const char* codepoint) {
    log_debug("texture_glyph_get_kerning called (stub)");
    (void)glyph;
    (void)codepoint;
    return 0.0f;
}

texture_atlas_t* texture_atlas_new(size_t width, size_t height, int depth) {
    log_debug("texture_atlas_new called (stub)");
    (void)width;
    (void)height;
    (void)depth;
    return NULL;
}

void texture_atlas_delete(texture_atlas_t* atlas) {
    log_debug("texture_atlas_delete called (stub)");
    (void)atlas;
}