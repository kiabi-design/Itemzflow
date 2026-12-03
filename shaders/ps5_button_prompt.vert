/*
    PS5 Button Prompt Vertex Shader
    Simple quad with hover scale
*/

attribute vec2 a_position;
attribute vec2 a_texCoord;

uniform float u_hover;
uniform vec2 u_scale;

varying vec2 vTexCoord;

void main() {
    vTexCoord = a_texCoord;

    vec2 pos = a_position;
    float scale = (u_hover > 0.5) ? 1.1 : 1.0;
    pos *= scale;
    pos *= u_scale;

    gl_Position = vec4(pos, 0.0, 1.0);
}