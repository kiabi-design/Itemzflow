/*
    PS5-style Notification Toast Shader
    Slides in from top-right with glass background
*/

precision mediump float;

uniform float u_time;
uniform float u_progress;  // 0.0 = hidden, 1.0 = visible
uniform vec3 u_iconColor;

varying vec2 vTexCoord;

void main() {
    vec2 uv = vTexCoord;
    vec2 center = vec2(0.5, 0.5);
    vec2 dist = abs(uv - center);

    // Rounded rectangle
    float rounded = 1.0 - smoothstep(0.48, 0.5, max(dist.x, dist.y));

    // Glass background
    vec3 bg = vec3(0.047, 0.106, 0.243) * 0.9;  // #0c1b3e with opacity
    vec3 borderColor = vec3(1.0, 1.0, 1.0) * 0.2;

    float border = smoothstep(0.485, 0.5, max(dist.x, dist.y));
    vec3 finalColor = mix(bg, borderColor, border) * rounded;

    // Left accent bar
    float accentBar = smoothstep(0.0, 0.03, uv.x);
    finalColor = mix(finalColor, u_iconColor, accentBar * rounded);

    // Subtle shine sweep
    float shine = smoothstep(0.5, 0.7, uv.x + sin(u_time * 1.5) * 0.3);
    finalColor += vec3(1.0, 1.0, 1.0) * shine * 0.05 * rounded;

    gl_FragColor = vec4(finalColor, 1.0);
}