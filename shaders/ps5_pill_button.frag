/*
    PS5-style Glass Pill Button Shader
    Frosted glass with blur, border, hover/active states
*/

precision mediump float;

uniform float u_time;
uniform float u_hover;
uniform float u_active;
uniform float u_focused;
uniform vec3 u_accentColor;
uniform sampler2D u_fontTexture;

varying vec2 vTexCoord;

void main() {
    vec2 uv = vTexCoord;
    vec2 center = vec2(0.5, 0.5);
    vec2 dist = abs(uv - center);

    // Pill shape (rounded rectangle with full height rounding)
    float pillRadius = 0.5;
    float pillWidth = 1.0;
    float rounded = 1.0 - smoothstep(pillRadius - 0.02, pillRadius, max(dist.x / pillWidth, dist.y));

    // Base glass background
    vec3 glassBg = vec3(1.0, 1.0, 1.0) * 0.16;  // rgba(255,255,255,0.16)

    // Border
    float borderWidth = 0.012;
    float border = smoothstep(pillRadius - borderWidth, pillRadius, max(dist.x / pillWidth, dist.y));
    vec3 borderColor = vec3(1.0, 1.0, 1.0) * 0.22;  // rgba(255,255,255,0.22)

    vec3 finalColor = glassBg * rounded;
    finalColor = mix(finalColor, borderColor, border);

    // State modifications
    if (u_active > 0.5) {
        // Active/pressed: darker, scaled down (handled in vertex)
        finalColor = glassBg * 0.7 * rounded;
        borderColor = vec3(1.0, 1.0, 1.0) * 0.4;
        finalColor = mix(finalColor, borderColor, border);
    } else if (u_hover > 0.5 || u_focused > 0.5) {
        // Hover/focus: brighter glass, white border, glow
        glassBg = vec3(1.0, 1.0, 1.0) * 0.28;  // rgba(255,255,255,0.28)
        borderColor = vec3(1.0, 1.0, 1.0) * 0.7;  // rgba(255,255,255,0.7)

        finalColor = glassBg * rounded;
        finalColor = mix(finalColor, borderColor, border);

        // Outer glow
        float outerGlow = smoothstep(pillRadius + 0.04, pillRadius, max(dist.x / pillWidth, dist.y));
        vec3 glowColor = mix(vec3(1.0, 1.0, 1.0), u_accentColor, 0.3);
        finalColor += glowColor * outerGlow * 0.22;
    }

    // Subtle highlight at top (glass effect)
    float highlight = smoothstep(0.3, 0.0, uv.y) * 0.08;
    finalColor += vec3(1.0, 1.0, 1.0) * highlight * rounded;

    // Apply pill mask
    finalColor *= rounded;

    gl_FragColor = vec4(finalColor, 1.0);
}