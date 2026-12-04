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

// ---------------------------------------------------------------------------
// Vector types
//
// GCC (and strict C++) do NOT allow a member that has a constructor inside an
// anonymous struct/union ("member with constructor not allowed in anonymous
// aggregate"), so the .xy/.zw/... swizzles can not simply be `vec2 xy;`.
// Instead every swizzle is a tiny constructor-less proxy (swizzle2) that
// overlays the owner's float[N] storage and converts to/from vec2/ivec2.
// ---------------------------------------------------------------------------

template <typename V, typename T, int N, int A, int B>
struct swizzle2 {
    T d[N];   // overlays the storage of the owning vector

    swizzle2() = default;
    swizzle2(const swizzle2&) = default;

    operator V() const { return V(d[A], d[B]); }

    swizzle2& operator=(const V& v) {
        const T a = v.x, b = v.y;   // read first: v may alias *this
        d[A] = a; d[B] = b;
        return *this;
    }
    swizzle2& operator=(const swizzle2& o) { return *this = V(o); }
    template <int C, int D>
    swizzle2& operator=(const swizzle2<V, T, N, C, D>& o) { return *this = V(o); }
};

// read-only 4-component swizzle (e.g. vec3::xxxx used as `rect -= pa.xxxx`)
template <typename V, typename T, int N, int A, int B, int C, int D>
struct swizzle4 {
    T d[N];
    swizzle4() = default;
    swizzle4(const swizzle4&) = default;
    operator V() const { return V(d[A], d[B], d[C], d[D]); }
};

// vec2 (.xy, .rg, .st, .uv, .data)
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
    vec2(float v_) : x(v_), y(v_) {}

    vec2 operator-() const { return vec2(-x, -y); }

    vec2& operator+=(const vec2& o) { x += o.x; y += o.y; return *this; }
    vec2& operator-=(const vec2& o) { x -= o.x; y -= o.y; return *this; }
    vec2& operator*=(const vec2& o) { x *= o.x; y *= o.y; return *this; }
    vec2& operator/=(const vec2& o) { x /= o.x; y /= o.y; return *this; }
    vec2& operator*=(float k) { x *= k; y *= k; return *this; }
    vec2& operator/=(float k) { x /= k; y /= k; return *this; }
};

// free operators: component-wise (GLSL semantics) + scalar forms.
// They are non-members so swizzle proxies (r.xy / resolution) convert implicitly.
inline vec2 operator+(const vec2& a, const vec2& b) { return vec2(a.x + b.x, a.y + b.y); }
inline vec2 operator-(const vec2& a, const vec2& b) { return vec2(a.x - b.x, a.y - b.y); }
inline vec2 operator*(const vec2& a, const vec2& b) { return vec2(a.x * b.x, a.y * b.y); }
inline vec2 operator/(const vec2& a, const vec2& b) { return vec2(a.x / b.x, a.y / b.y); }
inline vec2 operator+(const vec2& a, float k) { return vec2(a.x + k, a.y + k); }
inline vec2 operator-(const vec2& a, float k) { return vec2(a.x - k, a.y - k); }
inline vec2 operator*(const vec2& a, float k) { return vec2(a.x * k, a.y * k); }
inline vec2 operator/(const vec2& a, float k) { return vec2(a.x / k, a.y / k); }
inline vec2 operator+(float k, const vec2& a) { return vec2(k + a.x, k + a.y); }
inline vec2 operator-(float k, const vec2& a) { return vec2(k - a.x, k - a.y); }
inline vec2 operator*(float k, const vec2& a) { return vec2(k * a.x, k * a.y); }
inline vec2 operator/(float k, const vec2& a) { return vec2(k / a.x, k / a.y); }

// ivec2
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

// ivec3 (.xyz, .xy)  - used by GLES2_filemanager.cpp: ivec3 X = (ivec3){...}; l.item_sel = X.xy;
struct ivec3 {
    union {
        struct { int x, y, z; };
        struct { int r, g, b; };
        swizzle2<ivec2, int, 3, 0, 1> xy;
        int data[3];
    };

    ivec3() : x(0), y(0), z(0) {}
    ivec3(int x_, int y_, int z_) : x(x_), y(y_), z(z_) {}
    ivec3(int v) : x(v), y(v), z(v) {}
    ivec3(const ivec3& o) : x(o.x), y(o.y), z(o.z) {}
    ivec3& operator=(const ivec3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};

struct vec4;

#define FTGL_SWZ2_V(NAME, A, B) swizzle2<vec2, float, 3, A, B> NAME
#define FTGL_SWZ2_Q(NAME, A, B) swizzle2<vec2, float, 4, A, B> NAME

// vec3 (.xyz, .rgb, .stp, swizzles .xy .xz .yz ...)
struct vec3 {
    union {
        struct { float x, y, z; };
        struct { float r, g, b; };
        struct { float s, t, p; };
        FTGL_SWZ2_V(xy, 0, 1); FTGL_SWZ2_V(xz, 0, 2);
        FTGL_SWZ2_V(yx, 1, 0); FTGL_SWZ2_V(yz, 1, 2);
        FTGL_SWZ2_V(zx, 2, 0); FTGL_SWZ2_V(zy, 2, 1);
        swizzle4<vec4, float, 3, 0, 0, 0, 0> xxxx;
        swizzle4<vec4, float, 3, 1, 1, 1, 1> yyyy;
        swizzle4<vec4, float, 3, 2, 2, 2, 2> zzzz;
        float data[3];
    };

    vec3() : x(0), y(0), z(0) {}
    vec3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    vec3(float v) : x(v), y(v), z(v) {}
    vec3(const vec3& o) : x(o.x), y(o.y), z(o.z) {}
    // A union member with a user-provided copy-assignment (swizzle2) would make
    // the implicit vec3::operator= deleted, so it is spelled out.
    vec3& operator=(const vec3& o) { x = o.x; y = o.y; z = o.z; return *this; }

    vec3 operator+(const vec3& o) const { return vec3(x + o.x, y + o.y, z + o.z); }
    vec3 operator-(const vec3& o) const { return vec3(x - o.x, y - o.y, z - o.z); }
    vec3 operator*(float k) const { return vec3(x * k, y * k, z * k); }
    vec3 operator/(float k) const { return vec3(x / k, y / k, z / k); }
    vec3& operator+=(const vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    vec3& operator-=(const vec3& o) { x -= o.x; y -= o.y; z -= o.z; return *this; }
    vec3& operator*=(float k) { x *= k; y *= k; z *= k; return *this; }
    vec3& operator/=(float k) { x /= k; y /= k; z /= k; return *this; }
};

inline vec3 operator*(float k, const vec3& a) { return vec3(k * a.x, k * a.y, k * a.z); }
inline vec3 operator*(double k, const vec3& a) { return vec3((float)(k * a.x), (float)(k * a.y), (float)(k * a.z)); }
inline vec3 operator*(int k, const vec3& a) { return vec3((float)(k * a.x), (float)(k * a.y), (float)(k * a.z)); }

// vec4 (.xyzw, .rgba, .stpq, every 2-component swizzle: .xy .zw .xz .yw .wy .xw .zy ...)
struct vec4 {
    union {
        struct { float x, y, z, w; };
        struct { float r, g, b, a; };
        struct { float s, t, p, q; };
        FTGL_SWZ2_Q(xy, 0, 1); FTGL_SWZ2_Q(xz, 0, 2); FTGL_SWZ2_Q(xw, 0, 3);
        FTGL_SWZ2_Q(yx, 1, 0); FTGL_SWZ2_Q(yz, 1, 2); FTGL_SWZ2_Q(yw, 1, 3);
        FTGL_SWZ2_Q(zx, 2, 0); FTGL_SWZ2_Q(zy, 2, 1); FTGL_SWZ2_Q(zw, 2, 3);
        FTGL_SWZ2_Q(wx, 3, 0); FTGL_SWZ2_Q(wy, 3, 1); FTGL_SWZ2_Q(wz, 3, 2);
        swizzle4<vec4, float, 4, 0, 0, 0, 0> xxxx;
        swizzle4<vec4, float, 4, 1, 1, 1, 1> yyyy;
        swizzle4<vec4, float, 4, 2, 2, 2, 2> zzzz;
        swizzle4<vec4, float, 4, 3, 3, 3, 3> wwww;
        float data[4];
    };

    vec4() : x(0), y(0), z(0), w(0) {}
    vec4(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
    vec4(float v) : x(v), y(v), z(v), w(v) {}
    vec4(const vec3& v, float w_) : x(v.x), y(v.y), z(v.z), w(w_) {}
    vec4(const vec2& v, float z_, float w_) : x(v.x), y(v.y), z(z_), w(w_) {}
    vec4(const vec4& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
    vec4& operator=(const vec4& o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; }

    vec4 operator-() const { return vec4(-x, -y, -z, -w); }

    vec4& operator+=(const vec4& o) { x += o.x; y += o.y; z += o.z; w += o.w; return *this; }
    vec4& operator-=(const vec4& o) { x -= o.x; y -= o.y; z -= o.z; w -= o.w; return *this; }
    vec4& operator*=(const vec4& o) { x *= o.x; y *= o.y; z *= o.z; w *= o.w; return *this; }
    vec4& operator/=(const vec4& o) { x /= o.x; y /= o.y; z /= o.z; w /= o.w; return *this; }
    vec4& operator*=(float k) { x *= k; y *= k; z *= k; w *= k; return *this; }
    vec4& operator/=(float k) { x /= k; y /= k; z /= k; w /= k; return *this; }
};

inline vec4 operator+(const vec4& a, const vec4& b) { return vec4(a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w); }
inline vec4 operator-(const vec4& a, const vec4& b) { return vec4(a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w); }
inline vec4 operator*(const vec4& a, const vec4& b) { return vec4(a.x * b.x, a.y * b.y, a.z * b.z, a.w * b.w); }
inline vec4 operator/(const vec4& a, const vec4& b) { return vec4(a.x / b.x, a.y / b.y, a.z / b.z, a.w / b.w); }
inline vec4 operator+(const vec4& a, float k) { return vec4(a.x + k, a.y + k, a.z + k, a.w + k); }
inline vec4 operator-(const vec4& a, float k) { return vec4(a.x - k, a.y - k, a.z - k, a.w - k); }
inline vec4 operator*(const vec4& a, float k) { return vec4(a.x * k, a.y * k, a.z * k, a.w * k); }
inline vec4 operator/(const vec4& a, float k) { return vec4(a.x / k, a.y / k, a.z / k, a.w / k); }
inline vec4 operator+(float k, const vec4& a) { return vec4(k + a.x, k + a.y, k + a.z, k + a.w); }
inline vec4 operator-(float k, const vec4& a) { return vec4(k - a.x, k - a.y, k - a.z, k - a.w); }
inline vec4 operator*(float k, const vec4& a) { return vec4(k * a.x, k * a.y, k * a.z, k * a.w); }
inline vec4 operator/(float k, const vec4& a) { return vec4(k / a.x, k / a.y, k / a.z, k / a.w); }

// ivec4 (.xyzw, .rgba, .xy, .zw)
struct ivec4 {
    union {
        struct { int x, y, z, w; };
        struct { int r, g, b, a; };
        swizzle2<ivec2, int, 4, 0, 1> xy;
        swizzle2<ivec2, int, 4, 2, 3> zw;
        int data[4];
    };

    ivec4() : x(0), y(0), z(0), w(0) {}
    ivec4(int x_, int y_, int z_, int w_) : x(x_), y(y_), z(z_), w(w_) {}
    ivec4(int v) : x(v), y(v), z(v), w(v) {}
    ivec4(const ivec4& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
    ivec4& operator=(const ivec4& o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; }
};

#undef FTGL_SWZ2_V
#undef FTGL_SWZ2_Q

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
// texture_font_load_glyphs - inline stub implementation
static inline void texture_font_load_glyphs(texture_font_t* font, const char* codepoints) {
    (void)font; (void)codepoints; // unused in stub
}

// Atlas type (for font)
// same field layout as upstream freetype-gl (atlas->id / width / height / data are used)
typedef struct texture_atlas_t {
    void*          nodes;
    size_t         width;
    size_t         height;
    size_t         depth;
    size_t         used;
    unsigned int   id;
    unsigned char* data;
} texture_atlas_t;
texture_atlas_t* texture_atlas_new(size_t width, size_t height, int depth);
void texture_atlas_delete(texture_atlas_t* atlas);

// Font functions
typedef struct texture_font_t texture_font_t;
texture_font_t* texture_font_new_from_memory(texture_atlas_t* atlas, int font_size, const unsigned char* data, size_t size);

// Helper macros for vector initialization
#define VEC2(x, y) (vec2){(x), (y)}
#define VEC3(x, y, z) (vec3){(x), (y), (z)}
#define VEC4(x, y, z, w) (vec4){(x), (y), (z), (w)}
#define IVEC2(x, y) (ivec2){(x), (y)}
#define IVEC4(x, y, z, w) (ivec4){(x), (y), (z), (w)}

#endif // FREETYPE_GL_H