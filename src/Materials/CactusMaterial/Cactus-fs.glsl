#version 460
#extension GL_ARB_bindless_texture : require

in VTF {
    vec3 position;
    vec3 normale;
    vec2 uv;
    vec3 tangente;
    vec3 Ltan;
    vec3 Vtan;
};

layout(location = 0) out vec4 Color;
layout(bindless_sampler) uniform sampler2D tDiffus;
layout(bindless_sampler) uniform sampler2D tNormale;
layout(bindless_sampler) uniform sampler2D tAlpha;
layout(bindless_sampler) uniform sampler2D tTranslucency;

uniform float kA, kD, kS, s;
uniform vec3 couleurAmbiante, couleurDiffuse, couleurLumiere;
uniform float kTranslucency;

void main() {

    float alphaMask = texture(tAlpha, uv).r;
    if (alphaMask < 0.5) {
        discard;
    }

    vec3 N = normalize(texture(tNormale, uv).rgb * 2.0 - 1.0);
    vec3 L = normalize(Ltan);
    vec3 V = normalize(Vtan);
    vec3 R = reflect(-L, N);

    vec3 albedo = texture(tDiffus, uv).rgb;
    float transluc = texture(tTranslucency, uv).r;

    float diffus   = kD * max(dot(N, L), 0.0);
    float specular = kS * pow(max(dot(R, V), 0.0), s);

    vec3 translucidite = albedo * transluc * kTranslucency * couleurLumiere;

    vec3 ambiante = kA * couleurAmbiante * albedo;
    vec3 couleur  = ((ambiante + (diffus * albedo)) + specular) * couleurLumiere + translucidite;

    Color = vec4(couleur, 1.0);
}