/*
    PS5-style Tile/Selector Shader
    Active tile: white border + blue glow + scale
    Inactive tile: subtle border, scale on hover
*/

precision mediump float;

uniform float u_time;
uniform float u_selected;      // 1.0 = selected, 0.0 = not selected
uniform float u_hover;         // 1.0 = hovered/focused
uniform vec3 u_accentColor;    // App-specific accent color
uniform sampler2D u_texture;   // App icon texture

varying vec2 vTexCoord;

void main() {
    vec2 uv = vTexCoord;
    vec4 texColor = texture2D(u_texture, uv);

    // Tile background with app accent
    vec3 tileBg = vec3(0.05, 0.08, 0.15);  // Dark base

    // Distance from center for rounded rect effect
    vec2 center = vec2(0.5, 0.5);
    vec2 dist = abs(uv - center);
    float roundedRect = 1.0 - smoothstep(0.45, 0.5, max(dist.x, dist.y));

    // Border calculations
    float borderWidth = 0.015;
    float border = smoothstep(0.485, 0.5, max(dist.x, dist.y));

    vec3 finalColor = mix(tileBg, texColor.rgb, texColor.a) * roundedRect;

    if (u_selected > 0.5) {
        // SELECTED STATE: Bright white border + blue glow + pulse
        float pulse = sin(u_time * 2.5) * 0.5 + 0.5;
        float glowIntensity = mix(0.3, 0.6, pulse);

        // White border
        vec3 borderColor = vec3(0.96, 0.96, 0.96);
        finalColor = mix(finalColor, borderColor, border * 2.0);

        // Blue outer glow
        float outerGlow = smoothstep(0.52, 0.5, max(dist.x, dist.y));
        vec3 glowColor = mix(vec3(0.58, 0.77, 0.99), u_accentColor, 0.3);
        finalColor += glowColor * outerGlow * glowIntensity * 0.55;

        // Inner highlight
        float innerHighlight = smoothstep(0.47, 0.45, max(dist.x, dist.y));
        finalColor += vec3(1.0, 1.0, 1.0) * innerHighlight * 0.15;

    } else if (u_hover > 0.5) {
        // HOVER STATE: White border, slight scale handled in vertex
        float borderAlpha = 0.45;
        vec3 borderColor = vec3(1.0, 1.0, 1.0);
        finalColor = mix(finalColor, borderColor, border * borderAlpha);

        // Subtle accent glow
        float accentGlow = smoothstep(0.52, 0.5, max(dist.x, dist.y));
        finalColor += u_accentColor * accentGlow * 0.25;
    } else {
        // INACTIVE STATE: Very subtle border
        float borderAlpha = 0.09;
        vec3 borderColor = vec3(1.0, 1.0, 1.0);
        finalColor = mix(finalColor, borderColor, border * borderAlpha);
    }

    // Apply rounded rect mask
    finalColor *= roundedRect;

    // Subtle vignette on tile edges
    float vignette = 1.0 - 0.15 * smoothstep(0.4, 0.5, max(dist.x, dist.y));
    finalColor *= vignette;

    gl_FragColor = vec4(finalColor, 1.0);
}