/*
 * Minimal freetype-gl replacement for OpenOrbis toolchain
 * Provides vector types and stubs for font rendering functions
 * Original freetype-gl: https://github.com/rougier/freetype-gl
 * Extended with swizzle support (.xy, .zw, .yw, .wy, etc.) and r,g,b,a aliases
 * C++ operators for vector arithmetic
 */

#ifndef FREETYPE_GL_H
#define FREETYPE_GL_H

#include <stddef.h>
#include <stdint.h>

// vec2 with swizzle support (.xy, .rgba, .st, .uv)
struct vec2 {
    union {
        struct { float x, y; };
        struct { float r, g; };
        struct { float s, t; };
        struct { float u, v; };
        float data[2];
    };

    vec2() : x(0), y(0) {}
    vec2(float x_, float y_) : x(x_), y(y_) {}
    vec2(float v) : x(v), y(v) {}

    vec2 operator+(const vec2& other) const { return vec2(x + other.x, y + other.y); }
    vec2 operator-(const vec2& other) const { return vec2(x - other.x, y - other.y); }
    vec2 operator*(float scalar) const { return vec2(x * scalar, y * scalar); }
    vec2 operator/(float scalar) const { return vec2(x / scalar, y / scalar); }
    // Component-wise operations
    vec2 operator*(const vec2& other) const { return vec2(x * other.x, y * other.y); }
    vec2 operator/(const vec2& other) const { return vec2(x / other.x, y / other.y); }

    // Friend operators for double / vec2
    friend vec2 operator/(double scalar, const vec2& v) { return vec2(scalar / v.x, scalar / v.y); }
    friend vec2 operator/(float scalar, const vec2& v) { return vec2(scalar / v.x, scalar / v.y); }
    vec2& operator+=(const vec2& other) { x += other.x; y += other.y; return *this; }
    vec2& operator-=(const vec2& other) { x -= other.x; y -= other.y; return *this; }
    vec2& operator*=(float scalar) { x *= scalar; y *= scalar; return *this; }
    vec2& operator/=(float scalar) { x /= scalar; y /= scalar; return *this; }
    // Component-wise assignment
    vec2& operator*=(const vec2& other) { x *= other.x; y *= other.y; return *this; }
    vec2& operator/=(const vec2& other) { x /= other.x; y /= other.y; return *this; }
};

struct vec2_swizzle {
    float x, y;
    operator vec2() const { return vec2(x, y); }
    vec2_swizzle& operator=(const vec2& v) { x = v.x; y = v.y; return *this; }
    vec2 operator+(const vec2& v) const { return vec2(x, y) + v; }
    vec2 operator-(const vec2& v) const { return vec2(x, y) - v; }
    vec2 operator*(float v) const { return vec2(x, y) * v; }
    vec2 operator/(float v) const { return vec2(x, y) / v; }
    // Component-wise operations with vec2
    vec2 operator*(const vec2& v) const { return vec2(x * v.x, y * v.y); }
    vec2 operator/(const vec2& v) const { return vec2(x / v.x, y / v.y); }
};

// vec3 with swizzle support (.xy, .xz, .yz, etc.)
struct vec3 {
    union {
        struct { float x, y, z; };
        struct { float r, g, b; };
        struct { float s, t, p; };
        struct { vec2_swizzle xy; };  // Swizzle: .xy
        struct { vec2_swizzle xz; };  // Swizzle: .xz (overlaps, use carefully)
        struct { vec2_swizzle yz; };  // Swizzle: .yz (overlaps, use carefully)
        float data[3];
    };

    vec3() : x(0), y(0), z(0) {}
    vec3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    vec3(float v) : x(v), y(v), z(v) {}

    vec3 operator+(const vec3& other) const { return vec3(x + other.x, y + other.y, z + other.z); }
    vec3 operator-(const vec3& other) const { return vec3(x - other.x, y - other.y, z - other.z); }
    vec3 operator*(float scalar) const { return vec3(x * scalar, y * scalar, z * scalar); }
    vec3 operator/(float scalar) const { return vec3(x / scalar, y / scalar, z / scalar); }
    vec3& operator+=(const vec3& other) { x += other.x; y += other.y; z += other.z; return *this; }
    vec3& operator-=(const vec3& other) { x -= other.x; y -= other.y; z -= other.z; return *this; }
    vec3& operator*=(float scalar) { x *= scalar; y *= scalar; z *= scalar; return *this; }
    vec3& operator/=(float scalar) { x /= scalar; y /= scalar; z /= scalar; return *this; }

    // Friend operators for scalar / vec3 and scalar * vec3
    friend vec3 operator/(double scalar, const vec3& v) { return vec3(scalar / v.x, scalar / v.y, scalar / v.z); }
    friend vec3 operator/(float scalar, const vec3& v) { return vec3(scalar / v.x, scalar / v.y, scalar / v.z); }
    friend vec3 operator*(double scalar, const vec3& v) { return vec3(v.x * scalar, v.y * scalar, v.z * scalar); }
    friend vec3 operator*(float scalar, const vec3& v) { return vec3(v.x * scalar, v.y * scalar, v.z * scalar); }
    friend vec3 operator*(int scalar, const vec3& v) { return vec3(v.x * scalar, v.y * scalar, v.z * scalar); }
};

// vec4 with full swizzle support (.xy, .zw, .xyzw, .rgba, .yw, .wy, etc.)
struct vec4 {
    union {
        struct { float x, y, z, w; };
        struct { float r, g, b, a; };
        struct { float s, t, p, q; };
        struct { vec2_swizzle xy; vec2_swizzle zw; };  // Swizzle: .xy, .zw
        struct { vec2_swizzle yw; };           // Swizzle: .yw (y, w)
        struct { vec2_swizzle wy; };           // Swizzle: .wy (w, y)
        struct { vec2_swizzle xz; };           // Swizzle: .xz (x, z)
        struct { vec2_swizzle zx; };           // Swizzle: .zx (z, x)
        struct { vec2_swizzle xw; };           // Swizzle: .xw (x, w)
        struct { vec2_swizzle zy; };           // Swizzle: .zy (z, y)
        float data[4];
    };

    vec4() : x(0), y(0), z(0), w(0) {}
    vec4(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
    vec4(float v) : x(v), y(v), z(v), w(v) {}
    vec4(const vec3& v, float w_) : x(v.x), y(v.y), z(v.z), w(w_) {}
    vec4(const vec2& v, float z_, float w_) : x(v.x), y(v.y), z(z_), w(w_) {}

    vec4 operator+(const vec4& other) const { return vec4(x + other.x, y + other.y, z + other.z, w + other.w); }
    vec4 operator-(const vec4& other) const { return vec4(x - other.x, y - other.y, z - other.z, w - other.w); }
    vec4 operator*(float scalar) const { return vec4(x * scalar, y * scalar, z * scalar, w * scalar); }
    vec4 operator/(float scalar) const { return vec4(x / scalar, y / scalar, z / scalar, w / scalar); }
    vec4& operator+=(const vec4& other) { x += other.x; y += other.y; z += other.z; w += other.w; return *this; }
    vec4& operator-=(const vec4& other) { x -= other.x; y -= other.y; z -= other.z; w -= other.w; return *this; }
    vec4& operator*=(float scalar) { x *= scalar; y *= scalar; z *= scalar; w *= scalar; return *this; }
    vec4& operator/=(float scalar) { x /= scalar; y /= scalar; z /= scalar; w /= scalar; return *this; }

    // Friend operators for scalar / vec4 and scalar * vec4
    friend vec4 operator/(double scalar, const vec4& v) { return vec4(scalar / v.x, scalar / v.y, scalar / v.z, scalar / v.w); }
    friend vec4 operator/(float scalar, const vec4& v) { return vec4(scalar / v.x, scalar / v.y, scalar / v.z, scalar / v.w); }
    friend vec4 operator*(double scalar, const vec4& v) { return vec4(v.x * scalar, v.y * scalar, v.z * scalar, v.w * scalar); }
    friend vec4 operator*(float scalar, const vec4& v) { return vec4(v.x * scalar, v.y * scalar, v.z * scalar, v.w * scalar); }
};

// ivec2 with swizzle support
struct ivec2 {
    union {
        struct { int x, y; };
        struct { int r, g; };
        struct { int s, t; };
        int data[2];
    };

    ivec2() : x(0), y(0) {}
    ivec2(int x_, int y_) : x(x_), y(y_) {}
    ivec2(int v) : x(v), y(v) {}
};


struct ivec2_swizzle {
    int x, y;
    operator ivec2() const { return ivec2(x, y); }
    ivec2_swizzle& operator=(const ivec2& v) { x = v.x; y = v.y; return *this; }
};


// ivec4 with swizzle support
struct ivec4 {
    union {
        struct { int x, y, z, w; };
        struct { int r, g, b, a; };
        struct { ivec2_swizzle xy; ivec2_swizzle zw; };
        int data[4];
    };

    ivec4() : x(0), y(0), z(0), w(0) {}
    ivec4(int x_, int y_, int z_, int w_) : x(x_), y(y_), z(z_), w(w_) {}
    ivec4(int v) : x(v), y(v), z(v), w(v) {}
};

// ivec3 with swizzle support
struct ivec3 {
    union {
        struct { int x, y, z; };
        struct { int r, g, b; };
        struct { int s, t, p; };
        struct { ivec2_swizzle xy; };  // Swizzle: .xy
        int data[3];
    };

    ivec3() : x(0), y(0), z(0) {}
    ivec3(int x_, int y_, int z_) : x(x_), y(y_), z(z_) {}
    ivec3(int v) : x(v), y(v), z(v) {}
};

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
texture_font_t* texture_font_new_from_memory(void* atlas, float size, const unsigned char* data, size_t data_size);
void texture_font_delete(texture_font_t* font);
texture_glyph_t* texture_font_get_glyph(texture_font_t* font, const char* codepoint);
float texture_glyph_get_kerning(texture_glyph_t* glyph, const char* codepoint);
// texture_font_load_glyphs - inline stub implementation
static inline void texture_font_load_glyphs(texture_font_t* font, const char* codepoints) {
    (void)font; (void)codepoints; // unused in stub
}

// Atlas type (for font)
typedef struct texture_atlas_t {
    uint32_t id;         // OpenGL texture ID (using uint32_t to avoid GL dependency)
    size_t width;        // Atlas width
    size_t height;       // Atlas height
    int depth;           // Bit depth (1, 3, 4)
    unsigned char* data; // Pixel data
    size_t used;         // Used space
} texture_atlas_t;

texture_atlas_t* texture_atlas_new(size_t width, size_t height, int depth);
void texture_atlas_delete(texture_atlas_t* atlas);

// Helper macros for vector initialization
#define VEC2(x, y) (vec2){(x), (y)}
#define VEC3(x, y, z) (vec3){(x), (y), (z)}
#define VEC4(x, y, z, w) (vec4){(x), (y), (z), (w)}
#define IVEC2(x, y) (ivec2){(x), (y)}
#define IVEC4(x, y, z, w) (ivec4){(x), (y), (z), (w)}

#endif // FREETYPE_GL_H