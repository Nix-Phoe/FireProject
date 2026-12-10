#version 460
#extension GL_ARB_bindless_texture : require

in VTF {
    vec3 positionMonde;
    vec3 normaleMonde;
    vec3 tangenteMonde;
    vec3 bitangenteMonde;
    vec2 uv;
    vec3 positionLocale;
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
uniform vec3 dirCiel;
uniform vec3 couleurCiel;
uniform float rayonBraises;

float hasard(vec2 p) {
    return fract(sin(dot(p, vec2(127.1, 311.7))) * 43758.5453);
}

float bruit(vec2 p) {
    vec2 i = floor(p);
    vec2 f = smoothstep(0.0, 1.0, fract(p));
    return mix(mix(hasard(i), hasard(i + vec2(1, 0)), f.x),
               mix(hasard(i + vec2(0, 1)), hasard(i + vec2(1, 1)), f.x), f.y);
}

void main() {
    vec3 N = normalize(normaleMonde);
    vec3 albedo = couleur;

    if (avecTextures) {
        vec2 uvr = uv * repetition;
        vec3 n = texture(texNormales, uvr).rgb * 2.0 - 1.0;
        N = normalize(mat3(normalize(tangenteMonde), normalize(bitangenteMonde), N) * n);
        albedo = texture(texCouleur, uvr).rgb * couleur;
    }

    vec3 versFeu = posFeu - positionMonde;
    float d = length(versFeu);
    vec3 L = versFeu / d;
    vec3 V = normalize(posCam - positionMonde);
    vec3 H = normalize(L + V);

    float attenuation = 1.0 / (1.0 + 0.4 * d + 0.9 * d * d);

    float diffus = max((dot(N, L) + 0.35) / 1.35, 0.0); // la flamme est une source etendue
    float spec = speculaire * pow(max(dot(N, H), 0.0), 32.0) * step(0.0, dot(N, L));

    vec3 lumiereFeu = intensiteFeu * attenuation * couleurFeu;

    // Charbons : cendre sombre et taches lumineuses autour du centre du modele
    float braise = 0.0;
    if (rayonBraises > 0.0) {
        float r = length(positionLocale.xz) / rayonBraises;
        float taches = bruit(positionLocale.xz * 16.0) * bruit(mat2(0.8, 0.6, -0.6, 0.8) * positionLocale.xz * 33.0);
        braise = 2.0 * taches * (1.0 - smoothstep(0.3, 1.0, r));
        albedo *= mix(0.25, 1.0, smoothstep(0.5, 1.3, r));
    }

    vec3 c = couleurAmbiante * albedo
           + lumiereFeu * (diffus * albedo + spec)
           + emission * intensiteFeu * braise;

    // Lumiere des etoiles : directionnelle, modele de Phong
    float diffusCiel = max(dot(N, dirCiel), 0.0);
    float specCiel = speculaire * pow(max(dot(reflect(-dirCiel, N), V), 0.0), 32.0) * step(0.0, dot(N, dirCiel));
    c += couleurCiel * (diffusCiel * albedo + specCiel);

    Color = vec4(c, 1.0);
}
