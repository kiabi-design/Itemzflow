/*
    PS5 Toast Vertex Shader
    Handles slide-in animation from top-right
*/

attribute vec2 a_position;
attribute vec2 a_texCoord;

uniform float u_progress;
uniform vec2 u_scale;

varying vec2 vTexCoord;

void main() {
    vTexCoord = a_texCoord;

    vec2 pos = a_position;
    // Slide in from top-right (negative Y offset when hidden)
    float slideY = mix(-1.2, 0.0, u_progress);
    // Ease out cubic
    slideY = 1.0 - pow(1.0 - u_progress, 3.0);
    slideY = mix(-1.2, 0.0, slideY);

    pos.y += slideY;
    pos *= u_scale;

    gl_Position = vec4(pos, 0.0, 1.0);
}