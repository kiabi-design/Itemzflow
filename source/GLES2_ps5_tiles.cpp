/*
    PS5-style Tile Renderer for App Strip
    Selected tile: larger, white border, blue glow
    Inactive tiles: smaller, subtle border
*/

#include "defines.h"
#include "GLES2_common.h"
#include "utils.h"
#ifdef __ORBIS__
#include "shaders.h"
#else
#include "pc_shaders.h"
#endif
#include "ps5_icons.h"

extern double u_t;
extern vec2 resolution;

static GLuint ps5TileProgram = GL_NULL;
static GLuint ps5TileProgram_TimeLoc = GL_NULL;
static GLuint ps5TileProgram_SelectedLoc = GL_NULL;
static GLuint ps5TileProgram_HoverLoc = GL_NULL;
static GLuint ps5TileProgram_AccentLoc = GL_NULL;
static GLuint ps5TileProgram_TextureLoc = GL_NULL;
static GLuint ps5TileProgram_MVPLoc = GL_NULL;
static bool ps5TileInitialized = false;

static GLuint ps5PillProgram = GL_NULL;
static GLuint ps5PillProgram_TimeLoc = GL_NULL;
static GLuint ps5PillProgram_HoverLoc = GL_NULL;
static GLuint ps5PillProgram_ActiveLoc = GL_NULL;
static GLuint ps5PillProgram_FocusedLoc = GL_NULL;
static GLuint ps5PillProgram_AccentLoc = GL_NULL;
static GLuint ps5PillProgram_MVPLoc = GL_NULL;

static GLuint ps5PromptProgram = GL_NULL;
static GLuint ps5PromptProgram_HoverLoc = GL_NULL;
static GLuint ps5PromptProgram_GlyphColorLoc = GL_NULL;
static GLuint ps5PromptProgram_MVPLoc = GL_NULL;

static GLuint ps5ToastProgram = GL_NULL;
static GLuint ps5ToastProgram_TimeLoc = GL_NULL;
static GLuint ps5ToastProgram_ProgressLoc = GL_NULL;
static GLuint ps5ToastProgram_IconColorLoc = GL_NULL;
static GLuint ps5ToastProgram_MVPLoc = GL_NULL;

static GLuint tileQuadVBO = GL_NULL;
static GLuint pillQuadVBO = GL_NULL;

struct PS5Tile {
    int appIndex;
    vec4 rect;           // Screen position/size
    vec3 accentColor;    // App accent color
    GLuint iconTexture;  // App icon texture (or 0 for procedural)
    bool isSelected;
    bool isHovered;
    float scale;         // Current scale (animated)
    float targetScale;   // Target scale
};

#define MAX_TILES 16
static PS5Tile tiles[MAX_TILES];
static int tileCount = 0;

// Tile vertex data (position + texCoord)
static const float tileQuadVerts[] = {
    // x, y, u, v
    0.0f, 0.0f, 0.0f, 1.0f,
    1.0f, 0.0f, 1.0f, 1.0f,
    0.0f, 1.0f, 0.0f, 0.0f,
    1.0f, 1.0f, 1.0f, 0.0f,
};

void GLES2_PS5Tiles_Init() {
    if (ps5TileInitialized) return;

    // Initialize procedural icons
    PS5Icons_Init();

    // Tile shader (for app icons in strip)
    const char* tileVertSrc =
        "attribute vec2 a_Position;\n"
        "attribute vec2 a_TexCoord;\n"
        "uniform mat4 u_MVP;\n"
        "uniform float u_Selected;\n"
        "uniform float u_Hover;\n"
        "uniform vec2 u_Scale;\n"
        "varying vec2 v_TexCoord;\n"
        "void main() {\n"
        "    v_TexCoord = a_TexCoord;\n"
        "    vec2 pos = a_Position;\n"
        "    float scale = 1.0;\n"
        "    if (u_Selected > 0.5) scale = 1.35;\n"
        "    else if (u_Hover > 0.5) scale = 1.05;\n"
        "    pos = (pos - 0.5) * scale + 0.5;\n"
        "    pos *= u_Scale;\n"
        "    gl_Position = u_MVP * vec4(pos, 0.0, 1.0);\n"
        "}\n";

    const char* tileFragSrc =
        "precision mediump float;\n"
        "varying vec2 v_TexCoord;\n"
        "uniform float u_Time;\n"
        "uniform float u_Selected;\n"
        "uniform float u_Hover;\n"
        "uniform vec3 u_AccentColor;\n"
        "uniform sampler2D u_Texture;\n"
        "void main() {\n"
        "    vec2 uv = v_TexCoord;\n"
        "    vec4 texColor = texture2D(u_Texture, uv);\n"
        "    vec2 center = vec2(0.5, 0.5);\n"
        "    vec2 dist = abs(uv - center);\n"
        "    float roundedRect = 1.0 - smoothstep(0.45, 0.5, max(dist.x, dist.y));\n"
        "    \n"
        "    vec3 tileBg = vec3(0.05, 0.08, 0.15);\n"
        "    float borderWidth = 0.015;\n"
        "    float border = smoothstep(0.485, 0.5, max(dist.x, dist.y));\n"
        "    \n"
        "    vec3 finalColor = mix(tileBg, texColor.rgb, texColor.a) * roundedRect;\n"
        "    \n"
        "    if (u_Selected > 0.5) {\n"
        "        float pulse = sin(u_Time * 2.5) * 0.5 + 0.5;\n"
        "        float glowIntensity = mix(0.3, 0.6, pulse);\n"
        "        \n"
        "        // White border\n"
        "        vec3 borderColor = vec3(0.96, 0.96, 0.96);\n"
        "        finalColor = mix(finalColor, borderColor, border * 2.0);\n"
        "        \n"
        "        // Blue outer glow\n"
        "        float outerGlow = smoothstep(0.52, 0.5, max(dist.x, dist.y));\n"
        "        vec3 glowColor = mix(vec3(0.58, 0.77, 0.99), u_AccentColor, 0.3);\n"
        "        finalColor += glowColor * outerGlow * glowIntensity * 0.55;\n"
        "        \n"
        "        // Inner highlight\n"
        "        float innerHighlight = smoothstep(0.47, 0.45, max(dist.x, dist.y));\n"
        "        finalColor += vec3(1.0, 1.0, 1.0) * innerHighlight * 0.15;\n"
        "    } else if (u_Hover > 0.5) {\n"
        "        float borderAlpha = 0.45;\n"
        "        vec3 borderColor = vec3(1.0, 1.0, 1.0);\n"
        "        finalColor = mix(finalColor, borderColor, border * borderAlpha);\n"
        "        \n"
        "        float accentGlow = smoothstep(0.52, 0.5, max(dist.x, dist.y));\n"
        "        finalColor += u_AccentColor * accentGlow * 0.25;\n"
        "    } else {\n"
        "        float borderAlpha = 0.09;\n"
        "        vec3 borderColor = vec3(1.0, 1.0, 1.0);\n"
        "        finalColor = mix(finalColor, borderColor, border * borderAlpha);\n"
        "    }\n"
        "    \n"
        "    finalColor *= roundedRect;\n"
        "    float vignette = 1.0 - 0.15 * smoothstep(0.4, 0.5, max(dist.x, dist.y));\n"
        "    finalColor *= vignette;\n"
        "    \n"
        "    gl_FragColor = vec4(finalColor, 1.0);\n"
        "}\n";

    ps5TileProgram = ORBIS_CreateProgram(tileVertSrc, tileFragSrc);
    if (ps5TileProgram != GL_NULL) {
        ps5TileProgram_TimeLoc = glGetUniformLocation(ps5TileProgram, "u_Time");
        ps5TileProgram_SelectedLoc = glGetUniformLocation(ps5TileProgram, "u_Selected");
        ps5TileProgram_HoverLoc = glGetUniformLocation(ps5TileProgram, "u_Hover");
        ps5TileProgram_AccentLoc = glGetUniformLocation(ps5TileProgram, "u_AccentColor");
        ps5TileProgram_TextureLoc = glGetUniformLocation(ps5TileProgram, "u_Texture");
        ps5TileProgram_MVPLoc = glGetUniformLocation(ps5TileProgram, "u_MVP");
    }

    // Pill button shader (Play Game, etc.)
    const char* pillVertSrc =
        "attribute vec2 a_Position;\n"
        "attribute vec2 a_TexCoord;\n"
        "uniform mat4 u_MVP;\n"
        "uniform float u_Active;\n"
        "uniform vec2 u_Scale;\n"
        "varying vec2 v_TexCoord;\n"
        "void main() {\n"
        "    v_TexCoord = a_TexCoord;\n"
        "    vec2 pos = a_Position;\n"
        "    float scale = (u_Active > 0.5) ? 0.98 : 1.0;\n"
        "    pos *= scale;\n"
        "    pos *= u_Scale;\n"
        "    gl_Position = u_MVP * vec4(pos, 0.0, 1.0);\n"
        "}\n";

    const char* pillFragSrc =
        "precision mediump float;\n"
        "varying vec2 v_TexCoord;\n"
        "uniform float u_Time;\n"
        "uniform float u_Hover;\n"
        "uniform float u_Active;\n"
        "uniform float u_Focused;\n"
        "uniform vec3 u_AccentColor;\n"
        "void main() {\n"
        "    vec2 uv = v_TexCoord;\n"
        "    vec2 center = vec2(0.5, 0.5);\n"
        "    vec2 dist = abs(uv - center);\n"
        "    float pillRadius = 0.5;\n"
        "    float pillWidth = 1.0;\n"
        "    float rounded = 1.0 - smoothstep(pillRadius - 0.02, pillRadius, max(dist.x / pillWidth, dist.y));\n"
        "    \n"
        "    vec3 glassBg = vec3(1.0, 1.0, 1.0) * 0.16;\n"
        "    float borderWidth = 0.012;\n"
        "    float border = smoothstep(pillRadius - borderWidth, pillRadius, max(dist.x / pillWidth, dist.y));\n"
        "    vec3 borderColor = vec3(1.0, 1.0, 1.0) * 0.22;\n"
        "    \n"
        "    vec3 finalColor = glassBg * rounded;\n"
        "    finalColor = mix(finalColor, borderColor, border);\n"
        "    \n"
        "    if (u_Active > 0.5) {\n"
        "        finalColor = glassBg * 0.7 * rounded;\n"
        "        borderColor = vec3(1.0, 1.0, 1.0) * 0.4;\n"
        "        finalColor = mix(finalColor, borderColor, border);\n"
        "    } else if (u_Hover > 0.5 || u_Focused > 0.5) {\n"
        "        glassBg = vec3(1.0, 1.0, 1.0) * 0.28;\n"
        "        borderColor = vec3(1.0, 1.0, 1.0) * 0.7;\n"
        "        finalColor = glassBg * rounded;\n"
        "        finalColor = mix(finalColor, borderColor, border);\n"
        "        float outerGlow = smoothstep(pillRadius + 0.04, pillRadius, max(dist.x / pillWidth, dist.y));\n"
        "        vec3 glowColor = mix(vec3(1.0, 1.0, 1.0), u_AccentColor, 0.3);\n"
        "        finalColor += glowColor * outerGlow * 0.22;\n"
        "    }\n"
        "    \n"
        "    float highlight = smoothstep(0.3, 0.0, uv.y) * 0.08;\n"
        "    finalColor += vec3(1.0, 1.0, 1.0) * highlight * rounded;\n"
        "    finalColor *= rounded;\n"
        "    \n"
        "    gl_FragColor = vec4(finalColor, 1.0);\n"
        "}\n";

    ps5PillProgram = ORBIS_CreateProgram(pillVertSrc, pillFragSrc);
    if (ps5PillProgram != GL_NULL) {
        ps5PillProgram_TimeLoc = glGetUniformLocation(ps5PillProgram, "u_Time");
        ps5PillProgram_HoverLoc = glGetUniformLocation(ps5PillProgram, "u_Hover");
        ps5PillProgram_ActiveLoc = glGetUniformLocation(ps5PillProgram, "u_Active");
        ps5PillProgram_FocusedLoc = glGetUniformLocation(ps5PillProgram, "u_Focused");
        ps5PillProgram_AccentLoc = glGetUniformLocation(ps5PillProgram, "u_AccentColor");
        ps5PillProgram_MVPLoc = glGetUniformLocation(ps5PillProgram, "u_MVP");
    }

    // Button prompt shader (DualSense buttons at bottom)
    const char* promptVertSrc =
        "attribute vec2 a_Position;\n"
        "attribute vec2 a_TexCoord;\n"
        "uniform mat4 u_MVP;\n"
        "uniform float u_Hover;\n"
        "uniform vec2 u_Scale;\n"
        "varying vec2 v_TexCoord;\n"
        "void main() {\n"
        "    v_TexCoord = a_TexCoord;\n"
        "    vec2 pos = a_Position;\n"
        "    float scale = (u_Hover > 0.5) ? 1.1 : 1.0;\n"
        "    pos *= scale;\n"
        "    pos *= u_Scale;\n"
        "    gl_Position = u_MVP * vec4(pos, 0.0, 1.0);\n"
        "}\n";

    const char* promptFragSrc =
        "precision mediump float;\n"
        "varying vec2 v_TexCoord;\n"
        "uniform float u_Hover;\n"
        "uniform vec3 u_GlyphColor;\n"
        "uniform sampler2D u_GlyphTexture;\n"
        "void main() {\n"
        "    vec2 uv = v_TexCoord;\n"
        "    vec2 center = vec2(0.5, 0.5);\n"
        "    float dist = length(uv - center);\n"
        "    \n"
        "    float circle = 1.0 - smoothstep(0.48, 0.5, dist);\n"
        "    float border = smoothstep(0.485, 0.5, dist);\n"
        "    \n"
        "    vec3 bgColor = vec3(0.9, 0.9, 0.95);\n"
        "    vec3 borderColor = vec3(0.04, 0.09, 0.22);\n"
        "    \n"
        "    vec3 finalColor = mix(bgColor, borderColor, border) * circle;\n"
        "    \n"
        "    vec4 glyph = texture2D(u_GlyphTexture, uv);\n"
        "    if (glyph.a > 0.1) {\n"
        "        finalColor = mix(finalColor, u_GlyphColor, glyph.a);\n"
        "    }\n"
        "    \n"
        "    if (u_Hover > 0.5) {\n"
        "        finalColor = vec3(1.0, 1.0, 1.0) * circle;\n"
        "        if (glyph.a > 0.1) {\n"
        "            finalColor = mix(finalColor, u_GlyphColor, glyph.a);\n"
        "        }\n"
        "    }\n"
        "    \n"
        "    gl_FragColor = vec4(finalColor, circle);\n"
        "}\n";

    ps5PromptProgram = ORBIS_CreateProgram(promptVertSrc, promptFragSrc);
    if (ps5PromptProgram != GL_NULL) {
        ps5PromptProgram_HoverLoc = glGetUniformLocation(ps5PromptProgram, "u_Hover");
        ps5PromptProgram_GlyphColorLoc = glGetUniformLocation(ps5PromptProgram, "u_GlyphColor");
        ps5PromptProgram_MVPLoc = glGetUniformLocation(ps5PromptProgram, "u_MVP");
    }

    // Toast notification shader
    const char* toastVertSrc =
        "attribute vec2 a_Position;\n"
        "attribute vec2 a_TexCoord;\n"
        "uniform mat4 u_MVP;\n"
        "uniform float u_Progress;\n"
        "uniform vec2 u_Scale;\n"
        "varying vec2 v_TexCoord;\n"
        "void main() {\n"
        "    v_TexCoord = a_TexCoord;\n"
        "    vec2 pos = a_Position;\n"
        "    float slideY = mix(-1.2, 0.0, u_Progress);\n"
        "    slideY = 1.0 - pow(1.0 - u_Progress, 3.0);\n"
        "    slideY = mix(-1.2, 0.0, slideY);\n"
        "    pos.y += slideY;\n"
        "    pos *= u_Scale;\n"
        "    gl_Position = u_MVP * vec4(pos, 0.0, 1.0);\n"
        "}\n";

    const char* toastFragSrc =
        "precision mediump float;\n"
        "varying vec2 v_TexCoord;\n"
        "uniform float u_Time;\n"
        "uniform float u_Progress;\n"
        "uniform vec3 u_IconColor;\n"
        "void main() {\n"
        "    vec2 uv = v_TexCoord;\n"
        "    vec2 center = vec2(0.5, 0.5);\n"
        "    vec2 dist = abs(uv - center);\n"
        "    \n"
        "    float rounded = 1.0 - smoothstep(0.48, 0.5, max(dist.x, dist.y));\n"
        "    \n"
        "    vec3 bg = vec3(0.047, 0.106, 0.243) * 0.9;\n"
        "    vec3 borderColor = vec3(1.0, 1.0, 1.0) * 0.2;\n"
        "    \n"
        "    float border = smoothstep(0.485, 0.5, max(dist.x, dist.y));\n"
        "    vec3 finalColor = mix(bg, borderColor, border) * rounded;\n"
        "    \n"
        "    // Left accent bar\n"
        "    float accentBar = smoothstep(0.0, 0.03, uv.x);\n"
        "    finalColor = mix(finalColor, u_IconColor, accentBar * rounded);\n"
        "    \n"
        "    // Subtle shine sweep\n"
        "    float shine = smoothstep(0.5, 0.7, uv.x + sin(u_Time * 1.5) * 0.3);\n"
        "    finalColor += vec3(1.0, 1.0, 1.0) * shine * 0.05 * rounded;\n"
        "    \n"
        "    gl_FragColor = vec4(finalColor, rounded);\n"
        "}\n";

    ps5ToastProgram = ORBIS_CreateProgram(toastVertSrc, toastFragSrc);
    if (ps5ToastProgram != GL_NULL) {
        ps5ToastProgram_TimeLoc = glGetUniformLocation(ps5ToastProgram, "u_Time");
        ps5ToastProgram_ProgressLoc = glGetUniformLocation(ps5ToastProgram, "u_Progress");
        ps5ToastProgram_IconColorLoc = glGetUniformLocation(ps5ToastProgram, "u_IconColor");
        ps5ToastProgram_MVPLoc = glGetUniformLocation(ps5ToastProgram, "u_MVP");
    }

    // Create VBOs
    glGenBuffers(1, &tileQuadVBO);
    glBindBuffer(GL_ARRAY_BUFFER, tileQuadVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(tileQuadVerts), tileQuadVerts, GL_STATIC_DRAW);

    glGenBuffers(1, &pillQuadVBO);
    glBindBuffer(GL_ARRAY_BUFFER, pillQuadVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(tileQuadVerts), tileQuadVerts, GL_STATIC_DRAW);

    glBindBuffer(GL_ARRAY_BUFFER, 0);

    ps5TileInitialized = true;
}

void GLES2_PS5Tiles_Fini() {
    PS5Icons_Cleanup();

    if (ps5TileProgram != GL_NULL) glDeleteProgram(ps5TileProgram);
    if (ps5PillProgram != GL_NULL) glDeleteProgram(ps5PillProgram);
    if (ps5PromptProgram != GL_NULL) glDeleteProgram(ps5PromptProgram);
    if (ps5ToastProgram != GL_NULL) glDeleteProgram(ps5ToastProgram);
    if (tileQuadVBO != GL_NULL) glDeleteBuffers(1, &tileQuadVBO);
    if (pillQuadVBO != GL_NULL) glDeleteBuffers(1, &pillQuadVBO);

    ps5TileInitialized = false;
}

void GLES2_PS5Tiles_SetTile(int index, int appIndex, const vec4& rect, const vec3& accent, GLuint iconTex) {
    if (index < 0 || index >= MAX_TILES) return;

    tiles[index].appIndex = appIndex;
    tiles[index].rect = rect;
    tiles[index].accentColor = accent;
    tiles[index].iconTexture = iconTex;
    tiles[index].isSelected = false;
    tiles[index].isHovered = false;
    tiles[index].scale = 1.0f;
    tiles[index].targetScale = 1.0f;

    if (index >= tileCount) tileCount = index + 1;
}

void GLES2_PS5Tiles_Select(int index) {
    for (int i = 0; i < tileCount; i++) {
        tiles[i].isSelected = (i == index);
        tiles[i].targetScale = tiles[i].isSelected ? 1.35f : 1.0f;
    }
}

void GLES2_PS5Tiles_Hover(int index, bool hover) {
    if (index >= 0 && index < tileCount) {
        tiles[index].isHovered = hover;
    }
}

void GLES2_PS5Tiles_Render(int width, int height, int selectedIndex) {
    if (!ps5TileInitialized) GLES2_PS5Tiles_Init();
    if (!ps5TileInitialized) return;

    // Orthographic projection for screen coordinates
    mat4 proj = mat4_ortho(0, width, height, 0, -1, 1);

    glUseProgram(ps5TileProgram);
    glUniform1f(ps5TileProgram_TimeLoc, (float)u_t);
    glUniformMatrix4fv(ps5TileProgram_MVPLoc, 1, GL_FALSE, (float*)&proj);

    glEnable(GL_BLEND);
    glBlendEquation(GL_FUNC_ADD);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glBindBuffer(GL_ARRAY_BUFFER, tileQuadVBO);

    GLint posLoc = glGetAttribLocation(ps5TileProgram, "a_Position");
    GLint texLoc = glGetAttribLocation(ps5TileProgram, "a_TexCoord");

    glEnableVertexAttribArray(posLoc);
    glEnableVertexAttribArray(texLoc);

    glVertexAttribPointer(posLoc, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glVertexAttribPointer(texLoc, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));

    for (int i = 0; i < tileCount; i++) {
        PS5Tile& tile = tiles[i];

        // Smooth scale interpolation
        tile.scale += (tile.targetScale - tile.scale) * 0.15f;

        // Set uniforms
        glUniform1f(ps5TileProgram_SelectedLoc, tile.isSelected ? 1.0f : 0.0f);
        glUniform1f(ps5TileProgram_HoverLoc, tile.isHovered ? 1.0f : 0.0f);
        glUniform3f(ps5TileProgram_AccentLoc,
                    tile.accentColor.r, tile.accentColor.g, tile.accentColor.b);

        // Scale uniform
        vec2 scale = { tile.rect.z * tile.scale, tile.rect.w * tile.scale };
        GLint scaleLoc = glGetUniformLocation(ps5TileProgram, "u_Scale");
        glUniform2f(scaleLoc, scale.x, scale.y);

        // Bind texture (or use procedural)
        if (tile.iconTexture != 0) {
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, tile.iconTexture);
            glUniform1i(ps5TileProgram_TextureLoc, 0);
        } else {
            // Render procedural icon
            PS5IconParams iconParams = {
                (PS5IconType)tile.appIndex,
                tile.rect,
                tile.accentColor,
                tile.isSelected,
                (float)u_t
            };
            // Note: This would need a different approach - either render to texture
            // or use the icon shader directly. For now, bind a white texture.
            glBindTexture(GL_TEXTURE_2D, 0);
        }

        // MVP for this tile (translate to position)
        mat4 tileMvp = mat4_ortho(tile.rect.x, tile.rect.x + tile.rect.z,
                                  tile.rect.y + tile.rect.w, tile.rect.y, -1, 1);
        glUniformMatrix4fv(ps5TileProgram_MVPLoc, 1, GL_FALSE, (float*)&tileMvp);

        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    }

    glDisableVertexAttribArray(posLoc);
    glDisableVertexAttribArray(texLoc);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glDisable(GL_BLEND);
}

// Render a pill button (Play Game, etc.)
void GLES2_PS5PillButton_Render(const vec4& rect, const vec3& accent, bool hover, bool active, bool focused, const char* text) {
    if (!ps5TileInitialized) GLES2_PS5Tiles_Init();
    if (!ps5TileInitialized) return;

    mat4 proj = mat4_ortho(0, (float)resolution.x, (float)resolution.y, 0, -1, 1);

    glUseProgram(ps5PillProgram);
    glUniform1f(ps5PillProgram_TimeLoc, (float)u_t);
    glUniform1f(ps5PillProgram_HoverLoc, hover ? 1.0f : 0.0f);
    glUniform1f(ps5PillProgram_ActiveLoc, active ? 1.0f : 0.0f);
    glUniform1f(ps5PillProgram_FocusedLoc, focused ? 1.0f : 0.0f);
    glUniform3f(ps5PillProgram_AccentLoc, accent.r, accent.g, accent.b);
    glUniformMatrix4fv(ps5PillProgram_MVPLoc, 1, GL_FALSE, (float*)&proj);

    glEnable(GL_BLEND);
    glBlendEquation(GL_FUNC_ADD);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glBindBuffer(GL_ARRAY_BUFFER, pillQuadVBO);

    GLint posLoc = glGetAttribLocation(ps5PillProgram, "a_Position");
    GLint texLoc = glGetAttribLocation(ps5PillProgram, "a_TexCoord");

    glEnableVertexAttribArray(posLoc);
    glEnableVertexAttribArray(texLoc);
    glVertexAttribPointer(posLoc, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glVertexAttribPointer(texLoc, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));

    vec2 scale = { rect.z, rect.w };
    GLint scaleLoc = glGetUniformLocation(ps5PillProgram, "u_Scale");
    glUniform2f(scaleLoc, scale.x, scale.y);

    mat4 btnMvp = mat4_ortho(rect.x, rect.x + rect.z, rect.y + rect.w, rect.y, -1, 1);
    glUniformMatrix4fv(ps5PillProgram_MVPLoc, 1, GL_FALSE, (float*)&btnMvp);

    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

    glDisableVertexAttribArray(posLoc);
    glDisableVertexAttribArray(texLoc);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glDisable(GL_BLEND);

    // TODO: Render text on top using existing font system
}

// Render button prompt (DualSense buttons at bottom)
void GLES2_PS5ButtonPrompt_Render(const vec4& rect, const vec3& glyphColor, GLuint glyphTexture, bool hover) {
    if (!ps5TileInitialized) GLES2_PS5Tiles_Init();
    if (!ps5TileInitialized) return;

    mat4 proj = mat4_ortho(0, (float)resolution.x, (float)resolution.y, 0, -1, 1);

    glUseProgram(ps5PromptProgram);
    glUniform1f(ps5PromptProgram_HoverLoc, hover ? 1.0f : 0.0f);
    glUniform3f(ps5PromptProgram_GlyphColorLoc, glyphColor.r, glyphColor.g, glyphColor.b);
    glUniformMatrix4fv(ps5PromptProgram_MVPLoc, 1, GL_FALSE, (float*)&proj);

    glEnable(GL_BLEND);
    glBlendEquation(GL_FUNC_ADD);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glBindBuffer(GL_ARRAY_BUFFER, pillQuadVBO);

    GLint posLoc = glGetAttribLocation(ps5PromptProgram, "a_Position");
    GLint texLoc = glGetAttribLocation(ps5PromptProgram, "a_TexCoord");

    glEnableVertexAttribArray(posLoc);
    glEnableVertexAttribArray(texLoc);
    glVertexAttribPointer(posLoc, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glVertexAttribPointer(texLoc, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));

    vec2 scale = { rect.z, rect.w };
    GLint scaleLoc = glGetUniformLocation(ps5PromptProgram, "u_Scale");
    glUniform2f(scaleLoc, scale.x, scale.y);

    mat4 btnMvp = mat4_ortho(rect.x, rect.x + rect.z, rect.y + rect.w, rect.y, -1, 1);
    glUniformMatrix4fv(ps5PromptProgram_MVPLoc, 1, GL_FALSE, (float*)&btnMvp);

    if (glyphTexture != 0) {
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, glyphTexture);
    }

    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

    glDisableVertexAttribArray(posLoc);
    glDisableVertexAttribArray(texLoc);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glDisable(GL_BLEND);
}

// Render toast notification
void GLES2_PS5Toast_Render(const vec4& rect, const vec3& iconColor, float progress) {
    if (!ps5TileInitialized) GLES2_PS5Tiles_Init();
    if (!ps5TileInitialized) return;

    if (progress <= 0.0f) return;

    mat4 proj = mat4_ortho(0, (float)resolution.x, (float)resolution.y, 0, -1, 1);

    glUseProgram(ps5ToastProgram);
    glUniform1f(ps5ToastProgram_TimeLoc, (float)u_t);
    glUniform1f(ps5ToastProgram_ProgressLoc, progress);
    glUniform3f(ps5ToastProgram_IconColorLoc, iconColor.r, iconColor.g, iconColor.b);
    glUniformMatrix4fv(ps5ToastProgram_MVPLoc, 1, GL_FALSE, (float*)&proj);

    glEnable(GL_BLEND);
    glBlendEquation(GL_FUNC_ADD);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glBindBuffer(GL_ARRAY_BUFFER, pillQuadVBO);

    GLint posLoc = glGetAttribLocation(ps5ToastProgram, "a_Position");
    GLint texLoc = glGetAttribLocation(ps5ToastProgram, "a_TexCoord");

    glEnableVertexAttribArray(posLoc);
    glEnableVertexAttribArray(texLoc);
    glVertexAttribPointer(posLoc, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glVertexAttribPointer(texLoc, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));

    vec2 scale = { rect.z, rect.w };
    GLint scaleLoc = glGetUniformLocation(ps5ToastProgram, "u_Scale");
    glUniform2f(scaleLoc, scale.x, scale.y);

    mat4 toastMvp = mat4_ortho(rect.x, rect.x + rect.z, rect.y + rect.w, rect.y, -1, 1);
    glUniformMatrix4fv(ps5ToastProgram_MVPLoc, 1, GL_FALSE, (float*)&toastMvp);

    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

    glDisableVertexAttribArray(posLoc);
    glDisableVertexAttribArray(texLoc);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glDisable(GL_BLEND);
}