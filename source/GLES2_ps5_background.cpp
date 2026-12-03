/*
    PS5-style Dynamic Background Renderer
    Midnight blue with animated gradients, wave rings, and bokeh particles
    Ported from HTML concept to GLES2
*/

#include "defines.h"
#include "GLES2_common.h"
#include "utils.h"
#ifdef __ORBIS__
#include "shaders.h"
#else
#include "pc_shaders.h"
#endif

// PS5 Background Shader Programs
static GLuint ps5BgProgram = GL_NULL;
static GLuint ps5BgProgram_TimeLoc = GL_NULL;
static GLuint ps5BgProgram_ResLoc = GL_NULL;
static GLuint ps5BgVBO = GL_NULL;
static bool ps5BgInitialized = false;

// Full-screen quad vertices (position + texCoord)
static const float ps5BgQuadVerts[] = {
    // x, y, u, v
    -1.0f, -1.0f, 0.0f, 1.0f,
     1.0f, -1.0f, 1.0f, 1.0f,
    -1.0f,  1.0f, 0.0f, 0.0f,
     1.0f,  1.0f, 1.0f, 0.0f,
};

extern double u_t;  // Global time from main.cpp

void GLES2_PS5Background_Init(int width, int height) {
    if (ps5BgInitialized) return;

    // Load shader from file or use embedded
    // For now, use the same approach as rects - embed shader source
    const char* vertSrc =
        "attribute vec2 a_Position;\n"
        "attribute vec2 a_TexCoord;\n"
        "varying vec2 v_TexCoord;\n"
        "void main() {\n"
        "    v_TexCoord = a_TexCoord;\n"
        "    gl_Position = vec4(a_Position, 0.0, 1.0);\n"
        "}\n";

    const char* fragSrc =
        "precision mediump float;\n"
        "varying vec2 v_TexCoord;\n"
        "uniform float u_Time;\n"
        "uniform vec2 u_Resolution;\n"
        "\n"
        "// PS5 Color palette\n"
        "const vec3 BG_DEEP      = vec3(0.016, 0.027, 0.114);\n"
        "const vec3 BG_MID       = vec3(0.027, 0.086, 0.212);\n"
        "const vec3 BG_DARK      = vec3(0.016, 0.047, 0.129);\n"
        "const vec3 BLUE_GLOW    = vec3(0.145, 0.388, 0.922);\n"
        "const vec3 GOLD_GLOW    = vec3(0.918, 0.702, 0.031);\n"
        "const vec3 SKY_BLUE     = vec3(0.220, 0.729, 0.973);\n"
        "const vec3 AMBER_GOLD   = vec3(0.992, 0.749, 0.078);\n"
        "\n"
        "// Noise functions\n"
        "float hash(vec2 p) {\n"
        "    return fract(sin(dot(p, vec2(127.1, 311.7))) * 43758.5453);\n"
        "}\n"
        "float noise(vec2 p) {\n"
        "    vec2 i = floor(p);\n"
        "    vec2 f = fract(p);\n"
        "    f = f * f * (3.0 - 2.0 * f);\n"
        "    return mix(mix(hash(i), hash(i + vec2(1.0, 0.0)), f.x),\n"
        "               mix(hash(i + vec2(0.0, 1.0)), hash(i + vec2(1.0, 1.0)), f.x), f.y);\n"
        "}\n"
        "float fbm(vec2 p) {\n"
        "    float value = 0.0;\n"
        "    float amplitude = 0.5;\n"
        "    for (int i = 0; i < 5; i++) {\n"
        "        value += amplitude * noise(p);\n"
        "        p *= 2.0;\n"
        "        amplitude *= 0.5;\n"
        "    }\n"
        "    return value;\n"
        "}\n"
        "\n"
        "float radialGradient(vec2 center, float radius, vec2 uv) {\n"
        "    float dist = length(uv - center);\n"
        "    return smoothstep(radius, radius - 0.15, dist);\n"
        "}\n"
        "\n"
        "float waveRing(vec2 center, float baseRadius, float time, float speed) {\n"
        "    float pulse = sin(time * speed) * 0.5 + 0.5;\n"
        "    float radius = baseRadius + pulse * 0.08;\n"
        "    float dist = length(v_TexCoord - center);\n"
        "    return smoothstep(radius, radius - 0.02, dist) * (0.3 + pulse * 0.4);\n"
        "}\n"
        "\n"
        "float bokehParticle(vec2 uv, vec2 center, float size, float time, float delay, float speed) {\n"
        "    float t = time * speed + delay;\n"
        "    vec2 offset = vec2(sin(t * 0.7) * 0.02, cos(t * 0.5) * 0.022);\n"
        "    float dist = length(uv - center - offset);\n"
        "    float pulse = sin(t * 1.5) * 0.5 + 0.5;\n"
        "    float opacity = mix(0.15, 0.6, pulse);\n"
        "    return smoothstep(size, size - 0.01, dist) * opacity;\n"
        "}\n"
        "\n"
        "void main() {\n"
        "    vec2 uv = v_TexCoord;\n"
        "    \n"
        "    // Base gradient background\n"
        "    vec3 bg = mix(BG_DEEP, BG_MID, uv.y);\n"
        "    bg = mix(bg, BG_DARK, smoothstep(0.3, 0.8, uv.y));\n"
        "    \n"
        "    // Large blue radial glow (right side)\n"
        "    float blueGlow = radialGradient(vec2(0.78, 0.48), 0.7, uv);\n"
        "    bg += BLUE_GLOW * blueGlow * 0.34;\n"
        "    \n"
        "    // Gold radial glow\n"
        "    float goldGlow = radialGradient(vec2(0.82, 0.58), 0.45, uv);\n"
        "    bg += GOLD_GLOW * goldGlow * 0.16;\n"
        "    \n"
        "    // Animated wave rings (PS5 signature)\n"
        "    float ring1 = waveRing(vec2(1.15, 1.18), 1.6, u_Time, 0.11);\n"
        "    float ring2 = waveRing(vec2(1.08, 0.15), 1.3, u_Time, 0.13);\n"
        "    bg += AMBER_GOLD * ring1 * 0.12;\n"
        "    bg += SKY_BLUE * ring2 * 0.10;\n"
        "    \n"
        "    // Bokeh particles\n"
        "    vec3 bokehColors[4] = {\n"
        "        vec3(0.992, 0.878, 0.278),  // Gold\n"
        "        vec3(0.984, 0.749, 0.141),  // Amber\n"
        "        vec3(0.490, 0.827, 0.988),  // Sky blue\n"
        "        vec3(1.0, 1.0, 1.0)         // White\n"
        "    };\n"
        "    \n"
        "    for (int i = 0; i < 12; i++) {\n"
        "        float seed = float(i) * 17.3 + 42.0;\n"
        "        vec2 pos = vec2(\n"
        "            fract(sin(seed * 12.9898) * 43758.5453),\n"
        "            fract(sin(seed * 78.233) * 43758.5453)\n"
        "        );\n"
        "        float sz = mix(0.015, 0.035, fract(sin(seed * 39.346) * 43758.5453));\n"
        "        float delay = fract(sin(seed * 11.135) * 43758.5453) * 4.0;\n"
        "        float speed = mix(0.08, 0.15, fract(sin(seed * 55.543) * 43758.5453));\n"
        "        \n"
        "        float particle = bokehParticle(uv, pos, sz, u_Time, delay, speed);\n"
        "        bg += bokehColors[i % 4] * particle;\n"
        "    }\n"
        "    \n"
        "    // Vignette for text legibility\n"
        "    float vignetteX = smoothstep(0.0, 0.4, uv.x) * smoothstep(1.0, 0.6, uv.x);\n"
        "    float vignetteY = smoothstep(0.0, 0.3, uv.y) * smoothstep(1.0, 0.5, uv.y);\n"
        "    float vignette = max(vignetteX, vignetteY);\n"
        "    bg *= mix(0.65, 1.0, vignette);\n"
        "    \n"
        "    // Subtle film grain\n"
        "    float grain = (hash(uv * 100.0 + u_Time * 10.0) - 0.5) * 0.02;\n"
        "    bg += grain;\n"
        "    \n"
        "    // Gamma correction\n"
        "    gl_FragColor = vec4(pow(bg, vec3(1.0/2.2)), 1.0);\n"
        "}\n";

    ps5BgProgram = ORBIS_CreateProgram(vertSrc, fragSrc);
    if (ps5BgProgram == GL_NULL) {
        return;
    }

    ps5BgProgram_TimeLoc = glGetUniformLocation(ps5BgProgram, "u_Time");
    ps5BgProgram_ResLoc = glGetUniformLocation(ps5BgProgram, "u_Resolution");

    // Create VBO for full-screen quad
    glGenBuffers(1, &ps5BgVBO);
    glBindBuffer(GL_ARRAY_BUFFER, ps5BgVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(ps5BgQuadVerts), ps5BgQuadVerts, GL_STATIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    ps5BgInitialized = true;
}

void GLES2_PS5Background_Fini() {
    if (ps5BgProgram != GL_NULL) {
        glDeleteProgram(ps5BgProgram);
        ps5BgProgram = GL_NULL;
    }
    if (ps5BgVBO != GL_NULL) {
        glDeleteBuffers(1, &ps5BgVBO);
        ps5BgVBO = GL_NULL;
    }
    ps5BgInitialized = false;
}

void GLES2_PS5Background_Render(int width, int height) {
    if (!ps5BgInitialized) {
        GLES2_PS5Background_Init(width, height);
        if (!ps5BgInitialized) return;
    }

    glUseProgram(ps5BgProgram);

    // Set uniforms
    glUniform1f(ps5BgProgram_TimeLoc, (float)u_t);
    glUniform2f(ps5BgProgram_ResLoc, (float)width, (float)height);

    // Enable blending
    glEnable(GL_BLEND);
    glBlendEquation(GL_FUNC_ADD);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Disable depth test for background
    glDisable(GL_DEPTH_TEST);

    // Bind VBO
    glBindBuffer(GL_ARRAY_BUFFER, ps5BgVBO);

    GLint posLoc = glGetAttribLocation(ps5BgProgram, "a_Position");
    GLint texLoc = glGetAttribLocation(ps5BgProgram, "a_TexCoord");

    glEnableVertexAttribArray(posLoc);
    glEnableVertexAttribArray(texLoc);

    glVertexAttribPointer(posLoc, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glVertexAttribPointer(texLoc, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));

    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

    glDisableVertexAttribArray(posLoc);
    glDisableVertexAttribArray(texLoc);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
}