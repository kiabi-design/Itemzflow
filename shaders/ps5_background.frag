/*
    PS5-style Dynamic Background Shader
    Midnight blue with animated gradients, wave rings, and bokeh particles
    Ported from the HTML concept to GLSL ES 1.0 (OpenGL ES 2.0)
*/

precision mediump float;

uniform float u_time;
uniform vec2 u_resolution;
uniform vec2 u_mouse;

// PS5 Color palette
const vec3 BG_DEEP      = vec3(0.016, 0.027, 0.114);  // #040b1d
const vec3 BG_MID       = vec3(0.027, 0.086, 0.212);  // #071636
const vec3 BG_DARK      = vec3(0.016, 0.047, 0.129);  // #040c21
const vec3 BLUE_GLOW    = vec3(0.145, 0.388, 0.922);  // #2563eb
const vec3 GOLD_GLOW    = vec3(0.918, 0.702, 0.031);  // #eab308
const vec3 SKY_BLUE     = vec3(0.220, 0.729, 0.973);  // #38bdf8
const vec3 AMBER_GOLD   = vec3(0.992, 0.749, 0.078);  // #fbbe05

// Noise functions for organic movement
float hash(vec2 p) {
    return fract(sin(dot(p, vec2(127.1, 311.7))) * 43758.5453);
}

float noise(vec2 p) {
    vec2 i = floor(p);
    vec2 f = fract(p);
    f = f * f * (3.0 - 2.0 * f);
    return mix(mix(hash(i), hash(i + vec2(1.0, 0.0)), f.x),
               mix(hash(i + vec2(0.0, 1.0)), hash(i + vec2(1.0, 1.0)), f.x), f.y);
}

float fbm(vec2 p, int octaves) {
    float value = 0.0;
    float amplitude = 0.5;
    for (int i = 0; i < 5; i++) {
        if (i >= octaves) break;
        value += amplitude * noise(p);
        p *= 2.0;
        amplitude *= 0.5;
    }
    return value;
}

// Radial gradient helper
float radialGradient(vec2 center, float radius, vec2 uv) {
    float dist = length(uv - center);
    return smoothstep(radius, radius - 0.15, dist);
}

// Pulsing wave ring animation
float waveRing(vec2 center, float baseRadius, float time, float speed) {
    float pulse = sin(time * speed) * 0.5 + 0.5;
    float radius = baseRadius + pulse * 0.08;
    float dist = length(vTexCoord - center);
    return smoothstep(radius, radius - 0.02, dist) * (0.3 + pulse * 0.4);
}

// Bokeh particle
float bokehParticle(vec2 uv, vec2 center, float size, float time, float delay, float speed) {
    float t = time * speed + delay;
    vec2 offset = vec2(sin(t * 0.7) * 0.02, cos(t * 0.5) * 0.022);
    float dist = length(uv - center - offset);
    float pulse = sin(t * 1.5) * 0.5 + 0.5;
    float opacity = mix(0.15, 0.6, pulse);
    return smoothstep(size, size - 0.01, dist) * opacity;
}

varying vec2 vTexCoord;

void main() {
    vec2 uv = vTexCoord;
    vec2 center = vec2(0.5, 0.5);

    // Base gradient background (linear + radials)
    vec3 bg = mix(BG_DEEP, BG_MID, uv.y);
    bg = mix(bg, BG_DARK, smoothstep(0.3, 0.8, uv.y));

    // Large blue radial glow (right side, matching HTML concept at ~78% 48%)
    float blueGlow = radialGradient(vec2(0.78, 0.48), 0.7, uv);
    bg += BLUE_GLOW * blueGlow * 0.34;

    // Gold radial glow (right side, ~82% 58%)
    float goldGlow = radialGradient(vec2(0.82, 0.58), 0.45, uv);
    bg += GOLD_GLOW * goldGlow * 0.16;

    // Animated wave rings (PS5 signature)
    float ring1 = waveRing(vec2(1.15, 1.18), 1.6, u_time, 0.11);  // Large amber ring bottom-right
    float ring2 = waveRing(vec2(1.08, 0.15), 1.3, u_time, 0.13);  // Blue ring top-right
    bg += AMBER_GOLD * ring1 * 0.12;
    bg += SKY_BLUE * ring2 * 0.10;

    // Bokeh particles (floating dust)
    vec3 bokehColors[4] = {
        vec3(0.992, 0.878, 0.278),  // Gold
        vec3(0.984, 0.749, 0.141),  // Amber
        vec3(0.490, 0.827, 0.988),  // Sky blue
        vec3(1.0, 1.0, 1.0)         // White
    };

    // Generate pseudo-random particle positions
    for (int i = 0; i < 12; i++) {
        float seed = float(i) * 17.3 + 42.0;
        vec2 pos = vec2(
            fract(sin(seed * 12.9898) * 43758.5453),
            fract(sin(seed * 78.233) * 43758.5453)
        );
        float sz = mix(0.015, 0.035, fract(sin(seed * 39.346) * 43758.5453));
        float delay = fract(sin(seed * 11.135) * 43758.5453) * 4.0;
        float speed = mix(0.08, 0.15, fract(sin(seed * 55.543) * 43758.5453));

        float particle = bokehParticle(uv, pos, sz, u_time, delay, speed);
        bg += bokehColors[i % 4] * particle;
    }

    // Vignette for text legibility (left side dark, right side transparent)
    float vignetteX = smoothstep(0.0, 0.4, uv.x) * smoothstep(1.0, 0.6, uv.x);
    float vignetteY = smoothstep(0.0, 0.3, uv.y) * smoothstep(1.0, 0.5, uv.y);
    float vignette = max(vignetteX, vignetteY);
    bg *= mix(0.65, 1.0, vignette);

    // Subtle film grain
    float grain = (hash(uv * 100.0 + u_time * 10.0) - 0.5) * 0.02;
    bg += grain;

    // Output with gamma correction
    gl_FragColor = vec4(pow(bg, vec3(1.0/2.2)), 1.0);
}