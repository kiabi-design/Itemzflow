/*
    PS5 DualSense Button Prompt Shader
    Circular button glyphs with white background, dark glyph
*/

precision mediump float;

uniform float u_hover;
uniform vec3 u_glyphColor;  // Dark blue for glyph
uniform sampler2D u_glyphTexture;  // Button glyph (cross, circle, triangle, square, options)

varying vec2 vTexCoord;

void main() {
    vec2 uv = vTexCoord;
    vec2 center = vec2(0.5, 0.5);
    float dist = length(uv - center);

    // Circular background
    float circle = 1.0 - smoothstep(0.48, 0.5, dist);
    float border = smoothstep(0.485, 0.5, dist);

    // White background with slight transparency
    vec3 bgColor = vec3(0.9, 0.9, 0.95);
    vec3 borderColor = vec3(0.04, 0.09, 0.22);  // Dark blue #071636

    vec3 finalColor = mix(bgColor, borderColor, border) * circle;

    // Glyph (sampled from texture, dark blue)
    vec4 glyph = texture2D(u_glyphTexture, uv);
    if (glyph.a > 0.1) {
        finalColor = mix(finalColor, u_glyphColor, glyph.a);
    }

    // Hover effect: scale and brighten
    if (u_hover > 0.5) {
        finalColor = vec3(1.0, 1.0, 1.0) * circle;
        // Glyph becomes pure dark blue
        if (glyph.a > 0.1) {
            finalColor = mix(finalColor, u_glyphColor, glyph.a);
        }
    }

    gl_FragColor = vec4(finalColor, circle);
}