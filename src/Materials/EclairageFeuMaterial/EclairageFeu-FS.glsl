#version 460
#extension GL_ARB_bindless_texture : require

in VTF {
    vec3 positionMonde;
    vec3 normaleMonde;
    vec3 tangenteMonde;
    vec3 bitangenteMonde;
    vec2 uv;
};

layout(location = 0) out vec4 Color;

layout(bindless_sampler) uniform sampler2D texCouleur;
layout(bindless_sampler) uniform sampler2D texNormales;
uniform bool avecTextures;
uniform float repetition;

uniform vec3 couleur;
uniform vec3 emission;
uniform float speculaire;

uniform vec3 posFeu;
uniform vec3 couleurFeu;
uniform float intensiteFeu;
uniform vec3 posCam;
uniform vec3 couleurAmbiante;

void main() {
    vec3 N = normalize(normaleMonde);
    vec3 albedo = couleur;

    if (avecTextures) {
        vec2 uvr = uv * repetition;
        vec3 n = texture(texNormales, uvr).rgb * 2.0 - 1.0;
        N = normalize(mat3(normalize(tangenteMonde), normalize(bitangenteMonde), N) * n);
        albedo = texture(texCouleur, uvr).rgb;
    }

    vec3 versFeu = posFeu - positionMonde;
    float d = length(versFeu);
    vec3 L = versFeu / d;
    vec3 V = normalize(posCam - positionMonde);
    vec3 H = normalize(L + V);

    float attenuation = 1.0 / (1.0 + 0.5 * d + 0.5 * d * d);

    float diffus = max(dot(N, L), 0.0);
    float spec = speculaire * pow(max(dot(N, H), 0.0), 32.0) * step(0.0, dot(N, L));

    vec3 lumiereFeu = intensiteFeu * attenuation * couleurFeu;

    vec3 c = couleurAmbiante * albedo
           + lumiereFeu * (diffus * albedo + spec)
           + emission * intensiteFeu;

    Color = vec4(c, 1.0);
}
