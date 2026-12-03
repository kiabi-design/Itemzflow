/*
    PS5 Tile Vertex Shader
    Handles scale animation for selected/hovered tiles
*/

attribute vec2 a_position;
attribute vec2 a_texCoord;

uniform float u_selected;
uniform float u_hover;
uniform float u_time;
uniform vec2 u_scale;

varying vec2 vTexCoord;

void main() {
    vTexCoord = a_texCoord;

    vec2 pos = a_position;

    // Scale animation
    float targetScale = 1.0;
    if (u_selected > 0.5) {
        targetScale = 1.35;  // Selected tile is larger (matches HTML: 122px vs 70px)
    } else if (u_hover > 0.5) {
        targetScale = 1.05;  // Hover scale
    }

    // Smooth interpolation (could be done in CPU and passed as uniform)
    float scale = targetScale;

    pos *= scale;
    pos *= u_scale;

    gl_Position = vec4(pos, 0.0, 1.0);
}