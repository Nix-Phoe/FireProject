#version 460
#extension GL_ARB_bindless_texture : require

layout(bindless_sampler) uniform sampler2D texScene;
layout(bindless_sampler) uniform sampler2D texLueur;
uniform float intensiteLueur;

in vec2 uv;

layout(location = 0) out vec4 Color;

const vec3 LUMA = vec3(0.2126, 0.7152, 0.0722);

// Compresse doucement les valeurs au-dessus de 0.75 au lieu de les couper a 1
vec3 epaule(vec3 c) {
    vec3 exces = max(c - 0.75, 0.0);
    return min(c, 0.75) + exces / (1.0 + 4.0 * exces);
}

void main() {
    vec3 c = texture(texScene, uv).rgb + intensiteLueur * texture(texLueur, uv).rgb;

    // Etalonnage chaud : ombres bleutees de la nuit, tons clairs tires vers l'orange
    float luminance = dot(c, LUMA);
    c *= mix(vec3(0.9, 0.95, 1.1), vec3(1.1, 1.0, 0.85), smoothstep(0.05, 0.5, luminance));
    c = mix(vec3(dot(c, LUMA)), c, 1.15); // saturation

    c = epaule(max(c, 0.0));

    // Vignettage
    float r = length(uv - 0.5) * 1.414;
    c *= mix(1.0, 0.6, smoothstep(0.4, 1.0, r));

    Color = vec4(c, 1.0);
}
