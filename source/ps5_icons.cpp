/*
    PS5-style App Icons Implementation
    Vector-based icons drawn with GLES2 primitives
*/

#include "ps5_icons.h"
#include "GLES2_common.h"
#include "utils.h"
#include <vector>

// Math constants (avoid including math.h which has signbit conflicts in OpenOrbis toolchain)
#ifndef M_PI
#define M_PI 3.14159265358979323846f
#endif
#ifndef M_PI_2
#define M_PI_2 1.57079632679489661923f
#endif

// Shader for icon drawing (simple colored geometry)
static GLuint iconShader = GL_NULL;
static GLuint iconShaderColor = GL_NULL;
static GLuint iconShaderMVP = GL_NULL;
static bool shadersInitialized = false;

// Icon vertex buffer for dynamic geometry
static VertexBuffer iconVBO;

// Initialize icon rendering system
void PS5Icons_Init() {
    if (shadersInitialized) return;

    // Simple shader for colored geometry
    const char* vertSrc =
        "attribute vec2 a_position;\n"
        "attribute vec4 a_color;\n"
        "uniform mat4 u_mvp;\n"
        "varying vec4 v_color;\n"
        "void main() {\n"
        "    v_color = a_color;\n"
        "    gl_Position = u_mvp * vec4(a_position, 0.0, 1.0);\n"
        "}\n";

    const char* fragSrc =
        "precision mediump float;\n"
        "varying vec4 v_color;\n"
        "void main() {\n"
        "    gl_FragColor = v_color;\n"
        "}\n";

    iconShader = ORBIS_CreateProgram(vertSrc, fragSrc);
    if (iconShader != GL_NULL) {
        iconShaderColor = glGetAttribLocation(iconShader, "a_color");
        iconShaderMVP = glGetUniformLocation(iconShader, "u_mvp");
    }

    iconVBO = VertexBuffer("vertex:2f,color:4f");
    shadersInitialized = true;
}

void PS5Icons_Cleanup() {
    if (iconShader != GL_NULL) {
        glDeleteProgram(iconShader);
        iconShader = GL_NULL;
    }
    shadersInitialized = false;
}

// Helper to push a colored vertex
static inline void PushVertex(float x, float y, const vec4& color) {
    vertex_t vtx = { x, y, 0, color.r, color.g, color.b, color.a };
    iconVBO.push_back(&vtx, 1, nullptr, 0);
}

// Draw a circle using triangle fan
void PS5IconsInternal::DrawCircle(float cx, float cy, float r, const vec4& color, int segments) {
    if (segments < 3) segments = 32;

    // Center vertex
    PushVertex(cx, cy, color);

    // Perimeter vertices
    for (int i = 0; i <= segments; i++) {
        float angle = (float)i / segments * 2.0f * M_PI;
        float x = cx + cosf(angle) * r;
        float y = cy + sinf(angle) * r;
        PushVertex(x, y, color);
    }
}

// Draw circle outline using line strip
void PS5IconsInternal::DrawCircleOutline(float cx, float cy, float r, float thickness, const vec4& color, int segments) {
    if (segments < 3) segments = 64;

    for (int i = 0; i <= segments; i++) {
        float angle = (float)i / segments * 2.0f * M_PI;
        float x = cx + cosf(angle) * r;
        float y = cy + sinf(angle) * r;
        PushVertex(x, y, color);
    }
}

// Draw rounded rectangle
void PS5IconsInternal::DrawRoundedRect(const vec4& rect, float radius, const vec4& color) {
    float x = rect.x;
    float y = rect.y;
    float w = rect.z;
    float h = rect.w;

    // Clamp radius
    float maxR = fminf(w, h) * 0.5f;
    if (radius > maxR) radius = maxR;

    // Draw as triangle fan from center
    const int cornerSegments = 8;
    float centerX = x + w * 0.5f;
    float centerY = y + h * 0.5f;

    PushVertex(centerX, centerY, color);

    // Top edge
    for (int i = 0; i <= cornerSegments; i++) {
        float angle = M_PI + (float)i / cornerSegments * M_PI_2;
        float px = x + w - radius + cosf(angle) * radius;
        float py = y + radius + sinf(angle) * radius;
        PushVertex(px, py, color);
    }

    // Right edge
    for (int i = 0; i <= cornerSegments; i++) {
        float angle = M_PI * 1.5f + (float)i / cornerSegments * M_PI_2;
        float px = x + w - radius + cosf(angle) * radius;
        float py = y + h - radius + sinf(angle) * radius;
        PushVertex(px, py, color);
    }

    // Bottom edge
    for (int i = 0; i <= cornerSegments; i++) {
        float angle = 0.0f + (float)i / cornerSegments * M_PI_2;
        float px = x + radius + cosf(angle) * radius;
        float py = y + h - radius + sinf(angle) * radius;
        PushVertex(px, py, color);
    }

    // Left edge
    for (int i = 0; i <= cornerSegments; i++) {
        float angle = M_PI_2 + (float)i / cornerSegments * M_PI_2;
        float px = x + radius + cosf(angle) * radius;
        float py = y + radius + sinf(angle) * radius;
        PushVertex(px, py, color);
    }

    // Close
    PushVertex(x + radius, y, color);
}

// Draw line
void PS5IconsInternal::DrawLine(float x1, float y1, float x2, float y2, float thickness, const vec4& color) {
    // Draw as a thin quad
    float dx = x2 - x1;
    float dy = y2 - y1;
    float len = sqrtf(dx * dx + dy * dy);
    if (len == 0) return;

    dx /= len;
    dy /= len;

    float px = -dy * thickness * 0.5f;
    float py = dx * thickness * 0.5f;

    PushVertex(x1 + px, y1 + py, color);
    PushVertex(x1 - px, y1 - py, color);
    PushVertex(x2 + px, y2 + py, color);
    PushVertex(x2 - px, y2 - py, color);
}

// Draw path (polyline)
void PS5IconsInternal::DrawPath(const vec2* points, int count, float thickness, const vec4& color, bool closed) {
    if (count < 2) return;

    for (int i = 0; i < count - 1; i++) {
        DrawLine(points[i].x, points[i].y, points[i+1].x, points[i+1].y, thickness, color);
    }
    if (closed && count > 2) {
        DrawLine(points[count-1].x, points[count-1].y, points[0].x, points[0].y, thickness, color);
    }
}

// Draw filled triangle
void PS5IconsInternal::DrawTriangle(float x1, float y1, float x2, float y2, float x3, float y3, const vec4& color) {
    PushVertex(x1, y1, color);
    PushVertex(x2, y2, color);
    PushVertex(x3, y3, color);
}

// Render the icon VBO
static void FlushIconVBO(const mat4& mvp) {
    if (iconVBO.vertex_count == 0) return;

    glUseProgram(iconShader);
    glUniformMatrix4fv(iconShaderMVP, 1, GL_FALSE, (float*)&mvp);

    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(iconShaderColor);

    glBindBuffer(GL_ARRAY_BUFFER, iconVBO.vbo);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(vertex_t), (void*)0);
    glVertexAttribPointer(iconShaderColor, 4, GL_FLOAT, GL_FALSE, sizeof(vertex_t), (void*)(2 * sizeof(float)));

    glDrawArrays(GL_TRIANGLE_FAN, 0, iconVBO.vertex_count);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glDisableVertexAttribArray(0);
    glDisableVertexAttribArray(iconShaderColor);

    // Reset VBO for next icon
    iconVBO.vertex_count = 0;
    iconVBO.index_count = 0;
}

// Main render function
void PS5Icons_Render(const PS5IconParams& params) {
    if (!shadersInitialized) PS5Icons_Init();

    // Create orthographic projection for the icon rect
    mat4 mvp = mat4_ortho(params.rect.x, params.rect.x + params.rect.z,
                          params.rect.y + params.rect.w, params.rect.y,  // Y flipped for screen coords
                          -1.0f, 1.0f);

    // Dispatch to specific icon renderer
    switch (params.type) {
        case ICON_HB_STORE:
            PS5IconsInternal::DrawHBStore(params.rect, params.accentColor, params.isSelected, params.time);
            break;
        case ICON_APOLLO:
            PS5IconsInternal::DrawApollo(params.rect, params.accentColor, params.isSelected, params.time);
            break;
        case ICON_CHEATS_MANAGER:
            PS5IconsInternal::DrawCheatsManager(params.rect, params.accentColor, params.isSelected, params.time);
            break;
        case ICON_REMOTE_PKG:
            PS5IconsInternal::DrawRemotePKG(params.rect, params.accentColor, params.isSelected, params.time);
            break;
        case ICON_XCLOUD:
            PS5IconsInternal::DrawXCloud(params.rect, params.accentColor, params.isSelected, params.time);
            break;
        case ICON_DUMPER:
            PS5IconsInternal::DrawDumper(params.rect, params.accentColor, params.isSelected, params.time);
            break;
        case ICON_EHPIT:
            PS5IconsInternal::DrawEHPIT(params.rect, params.accentColor, params.isSelected, params.time);
            break;
        case ICON_GAME_LIBRARY:
            PS5IconsInternal::DrawGameLibrary(params.rect, params.accentColor, params.isSelected, params.time);
            break;
        case ICON_SETTINGS:
            PS5IconsInternal::DrawSettings(params.rect, params.accentColor, params.isSelected, params.time);
            break;
        case ICON_SEARCH:
            PS5IconsInternal::DrawSearch(params.rect, params.accentColor, params.isSelected, params.time);
            break;
        // PS5 DualSense Button Glyphs
        case ICON_CROSS:
            PS5IconsInternal::DrawCross(params.rect, params.accentColor, params.isSelected, params.time);
            break;
        case ICON_CIRCLE:
            PS5IconsInternal::DrawCircle(params.rect, params.accentColor, params.isSelected, params.time);
            break;
        case ICON_TRIANGLE:
            PS5IconsInternal::DrawTriangle(params.rect, params.accentColor, params.isSelected, params.time);
            break;
        case ICON_SQUARE:
            PS5IconsInternal::DrawSquare(params.rect, params.accentColor, params.isSelected, params.time);
            break;
        case ICON_OPTIONS:
            PS5IconsInternal::DrawOptions(params.rect, params.accentColor, params.isSelected, params.time);
            break;
        case ICON_L1:
            PS5IconsInternal::DrawL1(params.rect, params.accentColor, params.isSelected, params.time);
            break;
        case ICON_R1:
            PS5IconsInternal::DrawR1(params.rect, params.accentColor, params.isSelected, params.time);
            break;
        case ICON_DPAD_UP:
            PS5IconsInternal::DrawDpadUp(params.rect, params.accentColor, params.isSelected, params.time);
            break;
        case ICON_DPAD_DOWN:
            PS5IconsInternal::DrawDpadDown(params.rect, params.accentColor, params.isSelected, params.time);
            break;
        case ICON_DPAD_LEFT:
            PS5IconsInternal::DrawDpadLeft(params.rect, params.accentColor, params.isSelected, params.time);
            break;
        case ICON_DPAD_RIGHT:
            PS5IconsInternal::DrawDpadRight(params.rect, params.accentColor, params.isSelected, params.time);
            break;
        default:
            break;
    }

    FlushIconVBO(mvp);
}

// ============================================================================
// ICON IMPLEMENTATIONS
// ============================================================================

void PS5IconsInternal::DrawHBStore(const vec4& rect, const vec3& accent, bool selected, float time) {
    float cx = rect.x + rect.z * 0.5f;
    float cy = rect.y + rect.w * 0.5f;
    float scale = selected ? 1.0f : 0.65f;
    float s = fminf(rect.z, rect.w) * 0.4f * scale;

    vec4 white = {1, 1, 1, 1};
    vec4 accentCol = {accent.r, accent.g, accent.b, 1};
    vec4 darkBlue = {0.04f, 0.09f, 0.22f, 1};
    vec4 gold = {1.0f, 0.88f, 0.28f, 1};

    // Background circle
    DrawCircle(cx, cy, s * 1.1f, {0.2f, 0.35f, 0.65f, 1});

    // Shopping bag body
    float bagW = s * 0.7f;
    float bagH = s * 0.85f;
    float bagX = cx - bagW * 0.5f;
    float bagY = cy - bagH * 0.45f;

    DrawRoundedRect({bagX, bagY, bagW, bagH}, s * 0.08f, white);

    // Bag handle
    float handleR = s * 0.25f;
    DrawCircleOutline(cx, bagY, handleR, s * 0.06f, white, 32);

    // PS logo on bag
    float psSize = s * 0.28f;
    // P
    DrawLine(cx - psSize*0.3f, bagY + bagH*0.25f, cx - psSize*0.3f, bagY + bagH*0.75f, s*0.05f, darkBlue);
    DrawPath((vec2[]){
        {cx - psSize*0.3f, bagY + bagH*0.25f},
        {cx + psSize*0.1f, bagY + bagH*0.25f},
        {cx + psSize*0.1f, bagY + bagH*0.5f},
        {cx - psSize*0.3f, bagY + bagH*0.5f}
    }, 4, s*0.05f, darkBlue, false);
    // S
    vec2 sPts[] = {
        {cx + psSize*0.25f, bagY + bagH*0.25f},
        {cx + psSize*0.05f, bagY + bagH*0.25f},
        {cx + psSize*0.05f, bagY + bagH*0.5f},
        {cx + psSize*0.25f, bagY + bagH*0.5f},
        {cx + psSize*0.25f, bagY + bagH*0.75f},
        {cx + psSize*0.05f, bagY + bagH*0.75f}
    };
    DrawPath(sPts, 6, s*0.05f, darkBlue, false);

    if (selected) {
        // Animated sparkle
        float sparkle = sinf(time * 3.0f) * 0.5f + 0.5f;
        DrawCircle(cx + s*0.5f, cy - s*0.5f, s*0.08f * sparkle, gold);
    }
}

void PS5IconsInternal::DrawApollo(const vec4& rect, const vec3& accent, bool selected, float time) {
    float cx = rect.x + rect.z * 0.5f;
    float cy = rect.y + rect.w * 0.5f;
    float scale = selected ? 1.0f : 0.65f;
    float s = fminf(rect.z, rect.w) * 0.4f * scale;

    vec4 white = {1, 1, 1, 1};
    vec4 gold = {1.0f, 0.9f, 0.3f, 1};
    vec4 darkBlue = {0.05f, 0.1f, 0.25f, 1};
    vec4 accentCol = {accent.r, accent.g, accent.b, 1};

    // Outer ring (animated dash)
    float outerR = s * 0.95f;
    float dashPhase = fmodf(time * 0.5f, 1.0f);

    // Draw dashed circle as line segments
    for (int i = 0; i < 12; i++) {
        float start = (float)i / 12.0f * 2.0f * M_PI + dashPhase * 0.5f;
        float end = start + M_PI / 12.0f;
        for (int j = 0; j <= 4; j++) {
            float a = start + (float)j / 4.0f * (end - start);
            float x = cx + cosf(a) * outerR;
            float y = cy + sinf(a) * outerR;
            PushVertex(x, y, gold);
        }
    }

    // Inner circle
    DrawCircleOutline(cx, cy, s * 0.75f, s * 0.025f, gold);

    // Apollo "A" shape (stylized)
    float aSize = s * 0.55f;
    // Left leg
    DrawLine(cx - aSize*0.4f, cy + aSize*0.5f, cx, cy - aSize*0.5f, s*0.06f, gold);
    // Right leg
    DrawLine(cx, cy - aSize*0.5f, cx + aSize*0.4f, cy + aSize*0.5f, s*0.06f, gold);
    // Crossbar
    DrawLine(cx - aSize*0.25f, cy, cx + aSize*0.25f, cy, s*0.06f, gold);

    // Sparkle marks (save icon style)
    float sparkleR = s * 0.18f;
    // Top-left
    DrawLine(cx - sparkleR, cy - sparkleR*1.5f, cx - sparkleR*0.3f, cy - sparkleR*1.5f, s*0.03f, gold);
    DrawLine(cx - sparkleR*0.65f, cy - sparkleR*1.8f, cx - sparkleR*0.65f, cy - sparkleR*1.2f, s*0.03f, gold);
    // Top-right
    DrawLine(cx + sparkleR*0.3f, cy - sparkleR*1.5f, cx + sparkleR, cy - sparkleR*1.5f, s*0.03f, gold);
    DrawLine(cx + sparkleR*0.65f, cy - sparkleR*1.8f, cx + sparkleR*0.65f, cy - sparkleR*1.2f, s*0.03f, gold);
    // Bottom
    DrawLine(cx - sparkleR*0.3f, cy + sparkleR*1.5f, cx + sparkleR*0.3f, cy + sparkleR*1.5f, s*0.03f, gold);
    DrawLine(cx, cy + sparkleR*1.2f, cx, cy + sparkleR*1.8f, s*0.03f, gold);

    if (selected) {
        // Pulsing outer glow
        float pulse = sinf(time * 2.0f) * 0.5f + 0.5f;
        float glowR = s * (1.05f + pulse * 0.08f);
        DrawCircleOutline(cx, cy, glowR, s * 0.015f, {gold.r, gold.g, gold.b, 0.4f * pulse});
    }
}

void PS5IconsInternal::DrawCheatsManager(const vec4& rect, const vec3& accent, bool selected, float time) {
    float cx = rect.x + rect.z * 0.5f;
    float cy = rect.y + rect.w * 0.5f;
    float scale = selected ? 1.0f : 0.65f;
    float s = fminf(rect.z, rect.w) * 0.4f * scale;

    vec4 white = {1, 1, 1, 1};
    vec4 darkGrey = {0.2f, 0.2f, 0.25f, 1};

    // Code bracket symbols: { }
    float bracketH = s * 0.9f;
    float bracketW = s * 0.25f;
    float thick = s * 0.07f;

    // Left bracket {
    float leftX = cx - s * 0.35f;
    // Top horizontal
    DrawLine(leftX - bracketW, cy - bracketH*0.5f, leftX, cy - bracketH*0.5f, thick, white);
    // Vertical
    DrawLine(leftX, cy - bracketH*0.5f, leftX, cy + bracketH*0.5f, thick, white);
    // Bottom horizontal
    DrawLine(leftX, cy + bracketH*0.5f, leftX - bracketW, cy + bracketH*0.5f, thick, white);
    // Middle curve (simplified as diagonal)
    DrawLine(leftX - bracketW*0.5f, cy, leftX, cy, thick, white);

    // Right bracket }
    float rightX = cx + s * 0.35f;
    DrawLine(rightX, cy - bracketH*0.5f, rightX + bracketW, cy - bracketH*0.5f, thick, white);
    DrawLine(rightX, cy - bracketH*0.5f, rightX, cy + bracketH*0.5f, thick, white);
    DrawLine(rightX, cy + bracketH*0.5f, rightX + bracketW, cy + bracketH*0.5f, thick, white);
    DrawLine(rightX, cy, rightX + bracketW*0.5f, cy, thick, white);

    if (selected) {
        // Animated scanline
        float scanY = cy - bracketH*0.5f + fmodf(time * 0.8f, 1.0f) * bracketH;
        DrawLine(leftX - bracketW, scanY, rightX + bracketW, scanY, s*0.03f, {0, 1, 0.5f, 1});
    }
}

void PS5IconsInternal::DrawRemotePKG(const vec4& rect, const vec3& accent, bool selected, float time) {
    float cx = rect.x + rect.z * 0.5f;
    float cy = rect.y + rect.w * 0.5f;
    float scale = selected ? 1.0f : 0.65f;
    float s = fminf(rect.z, rect.w) * 0.4f * scale;

    vec4 white = {1, 1, 1, 1};
    vec4 gold = {1.0f, 0.88f, 0.28f, 1};
    vec4 skyBlue = {0.22f, 0.73f, 0.97f, 1};

    // Box/package shape
    float boxW = s * 0.8f;
    float boxH = s * 0.6f;
    float boxX = cx - boxW * 0.5f;
    float boxY = cy - boxH * 0.5f;
    DrawRoundedRect({boxX, boxY, boxW, boxH}, s * 0.06f, white);

    // Box lid
    DrawLine(boxX, boxY + boxH * 0.25f, boxX + boxW, boxY + boxH * 0.25f, s*0.03f, {0.8f, 0.8f, 0.8f, 1});

    // Signal/wifi waves (3 arcs)
    for (int i = 0; i < 3; i++) {
        float waveR = s * (0.35f + i * 0.18f);
        float thickness = s * 0.04f;
        // Draw arc on right side
        for (int j = 0; j <= 8; j++) {
            float angle = -M_PI_2 + (float)j / 8.0f * M_PI;
            float x = cx + boxW * 0.5f + cosf(angle) * waveR;
            float y = cy + sinf(angle) * waveR;
            PushVertex(x, y, skyBlue);
        }
    }

    // "Remote PKG" text indicator (small)
    if (selected) {
        // Animated signal pulse
        float pulse = sinf(time * 4.0f) * 0.5f + 0.5f;
        for (int i = 0; i < 3; i++) {
            float waveR = s * (0.35f + i * 0.18f) * (1.0f + pulse * 0.2f);
            for (int j = 0; j <= 8; j++) {
                float angle = -M_PI_2 + (float)j / 8.0f * M_PI;
                float x = cx + boxW * 0.5f + cosf(angle) * waveR;
                float y = cy + sinf(angle) * waveR;
                PushVertex(x, y, {gold.r, gold.g, gold.b, pulse * 0.6f});
            }
        }
    }
}

void PS5IconsInternal::DrawXCloud(const vec4& rect, const vec3& accent, bool selected, float time) {
    float cx = rect.x + rect.z * 0.5f;
    float cy = rect.y + rect.w * 0.5f;
    float scale = selected ? 1.0f : 0.65f;
    float s = fminf(rect.z, rect.w) * 0.4f * scale;

    vec4 white = {1, 1, 1, 1};
    vec4 darkBg = {0.06f, 0.09f, 0.16f, 1};
    vec4 skyBlue = {0.22f, 0.73f, 0.97f, 1};
    vec4 green = {0.28f, 0.87f, 0.5f, 1};

    // Controller outline
    float ctrlW = s * 1.0f;
    float ctrlH = s * 0.7f;
    float ctrlX = cx - ctrlW * 0.5f;
    float ctrlY = cy - ctrlH * 0.5f;
    DrawRoundedRect({ctrlX, ctrlY, ctrlW, ctrlH}, s * 0.15f, darkBg);

    // Left stick
    DrawCircleOutline(ctrlX + ctrlW * 0.25f, cy, s * 0.12f, s * 0.02f, white);
    // Right stick
    DrawCircleOutline(ctrlX + ctrlW * 0.75f, cy, s * 0.12f, s * 0.02f, white);

    // D-pad (left)
    float dpadS = s * 0.15f;
    float dpadX = ctrlX + ctrlW * 0.15f;
    float dpadY = cy + ctrlH * 0.1f;
    DrawLine(dpadX, dpadY - dpadS, dpadX, dpadY + dpadS, s*0.025f, white);
    DrawLine(dpadX - dpadS, dpadY, dpadX + dpadS, dpadY, s*0.025f, white);

    // Face buttons (right) - triangle, circle, cross, square
    float btnR = s * 0.06f;
    float btnCx = ctrlX + ctrlW * 0.82f;
    float btnCy = cy - ctrlH * 0.05f;
    // Triangle
    DrawTriangle(btnCx, btnCy - btnR, btnCx - btnR*0.86f, btnCy + btnR*0.5f, btnCx + btnR*0.86f, btnCy + btnR*0.5f, skyBlue);
    // Circle
    DrawCircleOutline(btnCx + btnR*1.8f, btnCy, btnR, s*0.015f, skyBlue);
    // Cross
    DrawLine(btnCx - btnR*0.7f, btnCy + btnR*1.5f - btnR*0.7f, btnCx + btnR*0.7f, btnCy + btnR*1.5f + btnR*0.7f, s*0.02f, skyBlue);
    DrawLine(btnCx + btnR*0.7f, btnCy + btnR*1.5f - btnR*0.7f, btnCx - btnR*0.7f, btnCy + btnR*1.5f + btnR*0.7f, s*0.02f, skyBlue);
    // Square
    DrawRoundedRect({btnCx - btnR*1.8f - btnR, btnCy + btnR*1.5f - btnR, btnR*2, btnR*2}, s*0.015f, skyBlue);

    // Cloud indicator (small cloud shape top-right)
    if (selected) {
        float cloudX = ctrlX + ctrlW * 0.8f;
        float cloudY = ctrlY + ctrlH * 0.1f;
        float cloudS = s * 0.08f;
        DrawCircle(cloudX, cloudY, cloudS, white);
        DrawCircle(cloudX + cloudS*0.7f, cloudY, cloudS*0.8f, white);
        DrawCircle(cloudX + cloudS*1.3f, cloudY, cloudS, white);
        DrawCircle(cloudX + cloudS*0.6f, cloudY - cloudS*0.6f, cloudS*0.7f, white);
    }
}

void PS5IconsInternal::DrawDumper(const vec4& rect, const vec3& accent, bool selected, float time) {
    float cx = rect.x + rect.z * 0.5f;
    float cy = rect.y + rect.w * 0.5f;
    float scale = selected ? 1.0f : 0.65f;
    float s = fminf(rect.z, rect.w) * 0.4f * scale;

    vec4 white = {1, 1, 1, 1};
    vec4 lightGrey = {0.7f, 0.7f, 0.75f, 1};
    vec4 darkGrey = {0.3f, 0.3f, 0.35f, 1};

    // Disc cartridge shape
    float cartW = s * 0.7f;
    float cartH = s * 0.9f;
    float cartX = cx - cartW * 0.5f;
    float cartY = cy - cartH * 0.5f;
    DrawRoundedRect({cartX, cartY, cartW, cartH}, s * 0.05f, lightGrey);

    // Inner dark area (disc)
    float discR = s * 0.28f;
    DrawCircle(cx, cy - s*0.05f, discR, darkGrey);
    // Disc hole
    DrawCircle(cx, cy - s*0.05f, s*0.04f, lightGrey);

    // Shutter/slot at bottom
    float shutterY = cartY + cartH * 0.7f;
    DrawRoundedRect({cartX + cartW*0.15f, shutterY, cartW*0.7f, cartH*0.15f}, s*0.02f, darkGrey);
    // Shutter lines
    for (int i = 1; i < 4; i++) {
        float lx = cartX + cartW * 0.15f + cartW * 0.7f * (float)i / 4.0f;
        DrawLine(lx, shutterY, lx, shutterY + cartH*0.15f, s*0.015f, lightGrey);
    }

    // Arrow pointing down (dump/extract)
    float arrX = cx;
    float arrY = cy + s * 0.35f;
    DrawTriangle(arrX, arrY + s*0.15f, arrX - s*0.1f, arrY - s*0.1f, arrX + s*0.1f, arrY - s*0.1f, white);

    if (selected) {
        // Animated data transfer lines
        float t = fmodf(time * 2.0f, 1.0f);
        for (int i = 0; i < 3; i++) {
            float y = cy - s*0.3f + t * s*0.6f + i * s*0.2f;
            DrawLine(cx - s*0.2f, y, cx + s*0.2f, y, s*0.02f, {0.2f, 1.0f, 0.5f, 1.0f - t});
        }
    }
}

void PS5IconsInternal::DrawEHPIT(const vec4& rect, const vec3& accent, bool selected, float time) {
    float cx = rect.x + rect.z * 0.5f;
    float cy = rect.y + rect.w * 0.5f;
    float scale = selected ? 1.0f : 0.65f;
    float s = fminf(rect.z, rect.w) * 0.4f * scale;

    vec4 white = {1, 1, 1, 1};
    vec4 gold = {1.0f, 0.88f, 0.28f, 1};
    vec4 darkBg = {0.08f, 0.05f, 0.02f, 1};

    // Rounded square background
    float boxS = s * 1.1f;
    float boxX = cx - boxS * 0.5f;
    float boxY = cy - boxS * 0.5f;
    DrawRoundedRect({boxX, boxY, boxS, boxS}, s * 0.12f, darkBg);

    // Border
    // Top
    DrawLine(boxX + s*0.12f, boxY, boxX + boxS - s*0.12f, boxY, s*0.03f, gold);
    // Bottom
    DrawLine(boxX + s*0.12f, boxY + boxS, boxX + boxS - s*0.12f, boxY + boxS, s*0.03f, gold);
    // Left
    DrawLine(boxX, boxY + s*0.12f, boxX, boxY + boxS - s*0.12f, s*0.03f, gold);
    // Right
    DrawLine(boxX + boxS, boxY + s*0.12f, boxX + boxS, boxY + boxS - s*0.12f, s*0.03f, gold);
    // Corners (quadrants)
    DrawCircleOutline(boxX + s*0.12f, boxY + s*0.12f, s*0.12f, s*0.03f, gold, 16);
    DrawCircleOutline(boxX + boxS - s*0.12f, boxY + s*0.12f, s*0.12f, s*0.03f, gold, 16);
    DrawCircleOutline(boxX + boxS - s*0.12f, boxY + boxS - s*0.12f, s*0.12f, s*0.03f, gold, 16);
    DrawCircleOutline(boxX + s*0.12f, boxY + boxS - s*0.12f, s*0.12f, s*0.03f, gold, 16);

    // EHPIT text (simplified as blocks)
    float txtY = cy - s*0.1f;
    float charW = s*0.14f;
    float charH = s*0.25f;
    float startX = cx - charW * 2.5f;

    // E
    DrawLine(startX, txtY, startX, txtY + charH, s*0.04f, gold);
    DrawLine(startX, txtY, startX + charW*0.7f, txtY, s*0.04f, gold);
    DrawLine(startX, txtY + charH*0.5f, startX + charW*0.5f, txtY + charH*0.5f, s*0.04f, gold);
    DrawLine(startX, txtY + charH, startX + charW*0.7f, txtY + charH, s*0.04f, gold);

    // H
    float hx = startX + charW*1.2f;
    DrawLine(hx, txtY, hx, txtY + charH, s*0.04f, gold);
    DrawLine(hx + charW, txtY, hx + charW, txtY + charH, s*0.04f, gold);
    DrawLine(hx, txtY + charH*0.5f, hx + charW, txtY + charH*0.5f, s*0.04f, gold);

    // P
    float px = startX + charW*2.4f;
    DrawLine(px, txtY, px, txtY + charH, s*0.04f, gold);
    DrawLine(px, txtY, px + charW*0.6f, txtY, s*0.04f, gold);
    DrawLine(px + charW*0.6f, txtY, px + charW*0.6f, txtY + charH*0.5f, s*0.04f, gold);
    DrawLine(px, txtY + charH*0.5f, px + charW*0.6f, txtY + charH*0.5f, s*0.04f, gold);

    // I
    float ix = startX + charW*3.6f;
    DrawLine(ix, txtY, ix, txtY + charH, s*0.04f, gold);

    // T
    float tx = startX + charW*4.2f;
    DrawLine(tx, txtY, tx + charW, txtY, s*0.04f, gold);
    DrawLine(tx + charW*0.5f, txtY, tx + charW*0.5f, txtY + charH, s*0.04f, gold);

    if (selected) {
        // Pulsing border glow
        float pulse = sinf(time * 2.5f) * 0.5f + 0.5f;
        vec4 glowGold = {gold.r, gold.g, gold.b, pulse * 0.5f};
        DrawLine(boxX + s*0.12f, boxY, boxX + boxS - s*0.12f, boxY, s*0.05f, glowGold);
        DrawLine(boxX + s*0.12f, boxY + boxS, boxX + boxS - s*0.12f, boxY + boxS, s*0.05f, glowGold);
        DrawLine(boxX, boxY + s*0.12f, boxX, boxY + boxS - s*0.12f, s*0.05f, glowGold);
        DrawLine(boxX + boxS, boxY + s*0.12f, boxX + boxS, boxY + boxS - s*0.12f, s*0.05f, glowGold);
    }
}

void PS5IconsInternal::DrawGameLibrary(const vec4& rect, const vec3& accent, bool selected, float time) {
    float cx = rect.x + rect.z * 0.5f;
    float cy = rect.y + rect.w * 0.5f;
    float scale = selected ? 1.0f : 0.65f;
    float s = fminf(rect.z, rect.w) * 0.4f * scale;

    vec4 white = {1, 1, 1, 1};
    vec4 darkBg = {0.07f, 0.11f, 0.19f, 1};

    // 2x2 grid of squares
    float gridS = s * 0.9f;
    float cellS = gridS * 0.45f;
    float gap = gridS * 0.05f;
    float startX = cx - gridS * 0.5f;
    float startY = cy - gridS * 0.5f;

    for (int row = 0; row < 2; row++) {
        for (int col = 0; col < 2; col++) {
            float x = startX + col * (cellS + gap);
            float y = startY + row * (cellS + gap);
            DrawRoundedRect({x, y, cellS, cellS}, s * 0.04f, darkBg);
            DrawRoundedRect({x, y, cellS, cellS}, s * 0.04f, white); // border
        }
    }

    // Third row indicator (two more)
    float y3 = startY + 2 * (cellS + gap);
    for (int col = 0; col < 2; col++) {
        float x = startX + col * (cellS + gap);
        DrawRoundedRect({x, y3, cellS, cellS}, s * 0.04f, {darkBg.r, darkBg.g, darkBg.b, 0.5f});
        DrawRoundedRect({x, y3, cellS, cellS}, s * 0.04f, {white.r, white.g, white.b, 0.5f});
    }

    if (selected) {
        // Highlight one cell with accent
        float pulse = sinf(time * 2.0f) * 0.5f + 0.5f;
        float x = startX + cellS + gap;
        float y = startY;
        vec4 highlight = {accent.r, accent.g, accent.b, pulse * 0.4f};
        DrawRoundedRect({x, y, cellS, cellS}, s * 0.04f, highlight);
    }
}

void PS5IconsInternal::DrawSettings(const vec4& rect, const vec3& accent, bool selected, float time) {
    float cx = rect.x + rect.z * 0.5f;
    float cy = rect.y + rect.w * 0.5f;
    float scale = selected ? 1.0f : 0.65f;
    float s = fminf(rect.z, rect.w) * 0.4f * scale;

    vec4 white = {1, 1, 1, 1};

    // Gear icon
    float outerR = s * 0.5f;
    float innerR = s * 0.22f;
    int teeth = 8;

    // Outer gear teeth
    for (int i = 0; i < teeth; i++) {
        float angle = (float)i / teeth * 2.0f * M_PI;
        float angleNext = (float)(i+1) / teeth * 2.0f * M_PI;
        float midAngle = angle + M_PI / teeth;

        float x1 = cx + cosf(angle) * outerR;
        float y1 = cy + sinf(angle) * outerR;
        float x2 = cx + cosf(angleNext) * outerR;
        float y2 = cy + sinf(angleNext) * outerR;
        float x3 = cx + cosf(midAngle) * (outerR + s*0.08f);
        float y3 = cy + sinf(midAngle) * (outerR + s*0.08f);

        DrawTriangle(x1, y1, x2, y2, x3, y3, white);
    }

    // Center circle
    DrawCircle(cx, cy, innerR * 0.7f, white);

    // Inner hole
    DrawCircle(cx, cy, innerR * 0.25f, {0,0,0,0});

    if (selected) {
        // Rotating gear animation
        float rot = time * 0.5f;
        float indR = outerR + s*0.12f;
        float indAngle = rot;
        DrawLine(cx, cy, cx + cosf(indAngle) * indR, cy + sinf(indAngle) * indR, s*0.03f, {1,1,1,0.6f});
    }
}

void PS5IconsInternal::DrawSearch(const vec4& rect, const vec3& accent, bool selected, float time) {
    float cx = rect.x + rect.z * 0.5f;
    float cy = rect.y + rect.w * 0.5f;
    float scale = selected ? 1.0f : 0.65f;
    float s = fminf(rect.z, rect.w) * 0.4f * scale;

    vec4 white = {1, 1, 1, 1};

    // Magnifying glass
    float lensR = s * 0.4f;
    float lensX = cx - s*0.1f;
    float lensY = cy - s*0.1f;
    DrawCircleOutline(lensX, lensY, lensR, s*0.04f, white);

    // Handle
    float hx1 = lensX + cosf(M_PI_4) * lensR;
    float hy1 = lensY + sinf(M_PI_4) * lensR;
    float hx2 = hx1 + s*0.35f;
    float hy2 = hy1 + s*0.35f;
    DrawLine(hx1, hy1, hx2, hy2, s*0.04f, white);
    // Handle end cap
    DrawCircleOutline(hx2, hy2, s*0.04f, s*0.03f, white);

    if (selected) {
        // Pulsing lens
        float pulse = sinf(time * 3.0f) * 0.5f + 0.5f;
        DrawCircleOutline(lensX, lensY, lensR * (1.0f + pulse * 0.1f), s*0.03f, {1,1,1,pulse*0.5f});
    }
}

// PS5 DualSense Button Glyphs
// ============================================================================

void PS5IconsInternal::DrawCross(const vec4& rect, const vec3& accent, bool selected, float time) {
    (void)accent; (void)selected; (void)time;
    float cx = rect.x + rect.z * 0.5f;
    float cy = rect.y + rect.w * 0.5f;
    float s = fminf(rect.z, rect.w) * 0.45f;
    vec4 white = {1, 1, 1, 1};

    // Cross shape (X)
    float armL = s * 0.7f;
    float armW = s * 0.12f;

    // Top-left to bottom-right
    DrawLine(cx - armL, cy - armL, cx + armL, cy + armL, armW, white);
    // Top-right to bottom-left
    DrawLine(cx + armL, cy - armL, cx - armL, cy + armL, armW, white);
}

void PS5IconsInternal::DrawCircle(const vec4& rect, const vec3& accent, bool selected, float time) {
    (void)accent; (void)selected; (void)time;
    float cx = rect.x + rect.z * 0.5f;
    float cy = rect.y + rect.w * 0.5f;
    float s = fminf(rect.z, rect.w) * 0.45f;
    vec4 white = {1, 1, 1, 1};

    DrawCircleOutline(cx, cy, s, s * 0.1f, white);
}

void PS5IconsInternal::DrawTriangle(const vec4& rect, const vec3& accent, bool selected, float time) {
    (void)accent; (void)selected; (void)time;
    float cx = rect.x + rect.z * 0.5f;
    float cy = rect.y + rect.w * 0.5f;
    float s = fminf(rect.z, rect.w) * 0.45f;
    vec4 white = {1, 1, 1, 1};

    // Upward pointing triangle
    float h = s * 1.1f;
    float w = s * 0.95f;
    DrawTriangle(cx, cy - h, cx - w, cy + h * 0.5f, cx + w, cy + h * 0.5f, white);
}

void PS5IconsInternal::DrawSquare(const vec4& rect, const vec3& accent, bool selected, float time) {
    (void)accent; (void)selected; (void)time;
    float cx = rect.x + rect.z * 0.5f;
    float cy = rect.y + rect.w * 0.5f;
    float s = fminf(rect.z, rect.w) * 0.45f;
    vec4 white = {1, 1, 1, 1};

    DrawRoundedRect({cx - s, cy - s, s * 2, s * 2}, s * 0.15f, white);
}

void PS5IconsInternal::DrawOptions(const vec4& rect, const vec3& accent, bool selected, float time) {
    (void)accent; (void)selected; (void)time;
    float cx = rect.x + rect.z * 0.5f;
    float cy = rect.y + rect.w * 0.5f;
    float s = fminf(rect.z, rect.w) * 0.35f;
    vec4 white = {1, 1, 1, 1};

    // Three horizontal lines (hamburger menu style)
    float lineW = s * 1.5f;
    float lineH = s * 0.12f;
    float gap = s * 0.35f;

    DrawRoundedRect({cx - lineW * 0.5f, cy - gap, lineW, lineH}, lineH * 0.5f, white);
    DrawRoundedRect({cx - lineW * 0.5f, cy, lineW, lineH}, lineH * 0.5f, white);
    DrawRoundedRect({cx - lineW * 0.5f, cy + gap, lineW, lineH}, lineH * 0.5f, white);
}

void PS5IconsInternal::DrawL1(const vec4& rect, const vec3& accent, bool selected, float time) {
    (void)accent; (void)selected; (void)time;
    float cx = rect.x + rect.z * 0.5f;
    float cy = rect.y + rect.w * 0.5f;
    float s = fminf(rect.z, rect.w) * 0.4f;
    vec4 white = {1, 1, 1, 1};

    // L1 shoulder button shape
    float w = s * 1.6f;
    float h = s * 0.8f;
    float r = h * 0.5f;
    DrawRoundedRect({cx - w * 0.5f, cy - h * 0.5f, w, h}, r, white);
    // "L1" text indicator (small)
    DrawLine(cx - s*0.3f, cy - s*0.2f, cx - s*0.3f, cy + s*0.2f, s*0.08f, {0.2f, 0.2f, 0.2f, 1});
    DrawLine(cx + s*0.1f, cy - s*0.2f, cx + s*0.1f, cy + s*0.2f, s*0.08f, {0.2f, 0.2f, 0.2f, 1});
    DrawLine(cx + s*0.1f, cy, cx + s*0.35f, cy, s*0.08f, {0.2f, 0.2f, 0.2f, 1});
}

void PS5IconsInternal::DrawR1(const vec4& rect, const vec3& accent, bool selected, float time) {
    (void)accent; (void)selected; (void)time;
    float cx = rect.x + rect.z * 0.5f;
    float cy = rect.y + rect.w * 0.5f;
    float s = fminf(rect.z, rect.w) * 0.4f;
    vec4 white = {1, 1, 1, 1};

    // R1 shoulder button shape
    float w = s * 1.6f;
    float h = s * 0.8f;
    float r = h * 0.5f;
    DrawRoundedRect({cx - w * 0.5f, cy - h * 0.5f, w, h}, r, white);
    // "R1" text indicator
    DrawLine(cx - s*0.35f, cy, cx - s*0.1f, cy, s*0.08f, {0.2f, 0.2f, 0.2f, 1});
    DrawLine(cx + s*0.1f, cy - s*0.2f, cx + s*0.1f, cy + s*0.2f, s*0.08f, {0.2f, 0.2f, 0.2f, 1});
    DrawLine(cx + s*0.3f, cy - s*0.2f, cx + s*0.3f, cy + s*0.2f, s*0.08f, {0.2f, 0.2f, 0.2f, 1});
    DrawLine(cx + s*0.1f, cy - s*0.2f, cx + s*0.3f, cy - s*0.2f, s*0.08f, {0.2f, 0.2f, 0.2f, 1});
}

void PS5IconsInternal::DrawDpadUp(const vec4& rect, const vec3& accent, bool selected, float time) {
    (void)accent; (void)selected; (void)time;
    float cx = rect.x + rect.z * 0.5f;
    float cy = rect.y + rect.w * 0.5f;
    float s = fminf(rect.z, rect.w) * 0.35f;
    vec4 white = {1, 1, 1, 1};

    // Up arrow
    DrawTriangle(cx, cy - s, cx - s*0.7f, cy + s*0.4f, cx + s*0.7f, cy + s*0.4f, white);
}

void PS5IconsInternal::DrawDpadDown(const vec4& rect, const vec3& accent, bool selected, float time) {
    (void)accent; (void)selected; (void)time;
    float cx = rect.x + rect.z * 0.5f;
    float cy = rect.y + rect.w * 0.5f;
    float s = fminf(rect.z, rect.w) * 0.35f;
    vec4 white = {1, 1, 1, 1};

    // Down arrow
    DrawTriangle(cx, cy + s, cx - s*0.7f, cy - s*0.4f, cx + s*0.7f, cy - s*0.4f, white);
}

void PS5IconsInternal::DrawDpadLeft(const vec4& rect, const vec3& accent, bool selected, float time) {
    (void)accent; (void)selected; (void)time;
    float cx = rect.x + rect.z * 0.5f;
    float cy = rect.y + rect.w * 0.5f;
    float s = fminf(rect.z, rect.w) * 0.35f;
    vec4 white = {1, 1, 1, 1};

    // Left arrow
    DrawTriangle(cx - s, cy, cx + s*0.4f, cy - s*0.7f, cx + s*0.4f, cy + s*0.7f, white);
}

void PS5IconsInternal::DrawDpadRight(const vec4& rect, const vec3& accent, bool selected, float time) {
    (void)accent; (void)selected; (void)time;
    float cx = rect.x + rect.z * 0.5f;
    float cy = rect.y + rect.w * 0.5f;
    float s = fminf(rect.z, rect.w) * 0.35f;
    vec4 white = {1, 1, 1, 1};

    // Right arrow
    DrawTriangle(cx + s, cy, cx - s*0.4f, cy - s*0.7f, cx - s*0.4f, cy + s*0.7f, white);
}