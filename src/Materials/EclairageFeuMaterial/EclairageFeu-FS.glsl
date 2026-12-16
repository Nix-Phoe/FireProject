#version 460
#extension GL_ARB_bindless_texture : require

in VTF {
    vec3 positionMonde;
    vec3 positionLocale;
    vec3 normaleMonde;
    vec3 tangenteMonde;
    vec3 bitangenteMonde;
    vec2 uv;
};

layout(location = 0) out vec4 Color;

// Surface
layout(bindless_sampler) uniform sampler2D texCouleur;
layout(bindless_sampler) uniform sampler2D texNormales;
uniform vec3 teinte;
uniform float repetition;
uniform float speculaire;
uniform float rayonBraises;
uniform vec3 couleurBraises;

// Lumieres
uniform vec3 posCam;
uniform vec3 posFeu;
uniform vec3 couleurFeu;
uniform float intensiteFeu;
uniform vec3 couleurAmbiante;
uniform vec3 dirEtoiles;
uniform vec3 couleurEtoiles;

float hasard(vec2 p) {
    return fract(sin(dot(p, vec2(127.1, 311.7))) * 43758.5453);
}

float bruit(vec2 p) {
    vec2 i = floor(p);
    vec2 f = smoothstep(0.0, 1.0, fract(p));
    return mix(mix(hasard(i), hasard(i + vec2(1, 0)), f.x),
               mix(hasard(i + vec2(0, 1)), hasard(i + vec2(1, 1)), f.x), f.y);
}

// Lumiere ponctuelle du feu (Blinn-Phong)
vec3 eclairageFeu(vec3 N, vec3 V, vec3 albedo) {
    vec3 versFeu = posFeu - positionMonde;
    float d = length(versFeu);
    vec3 L = versFeu / d;

    float attenuation = 1.0 / (1.0 + 0.4 * d + 0.9 * d * d);
    float diffus = max((dot(N, L) + 0.35) / 1.35, 0.0); // la flamme est une source etendue
    float spec = speculaire * pow(max(dot(N, normalize(L + V)), 0.0), 32.0) * step(0.0, dot(N, L));

    return intensiteFeu * attenuation * couleurFeu * (diffus * albedo + spec);
}

// Lumiere directionnelle du ciel (Phong)
vec3 eclairageEtoiles(vec3 N, vec3 V, vec3 albedo) {
    float diffus = max(dot(N, dirEtoiles), 0.0);
    float spec = speculaire * pow(max(dot(reflect(-dirEtoiles, N), V), 0.0), 32.0) * step(0.0, dot(N, dirEtoiles));

    return couleurEtoiles * (diffus * albedo + spec);
}

// Assombrit la surface en cendre autour du feu et retourne la lumiere des charbons
vec3 braises(inout vec3 albedo) {
    if (rayonBraises <= 0.0)
        return vec3(0.0);

    float r = length(positionLocale.xz) / rayonBraises;
    float taches = bruit(positionLocale.xz * 16.0) * bruit(mat2(0.8, 0.6, -0.6, 0.8) * positionLocale.xz * 33.0);
    albedo *= mix(0.25, 1.0, smoothstep(0.5, 1.3, r));

    return couleurBraises * intensiteFeu * 2.0 * taches * (1.0 - smoothstep(0.3, 1.0, r));
}

void main() {
    vec2 uvr = uv * repetition;
    mat3 TBN = mat3(normalize(tangenteMonde), normalize(bitangenteMonde), normalize(normaleMonde));

    vec3 N = normalize(TBN * (texture(texNormales, uvr).rgb * 2.0 - 1.0));
    vec3 V = normalize(posCam - positionMonde);
    vec3 albedo = texture(texCouleur, uvr).rgb * teinte;
    vec3 emission = braises(albedo);

    vec3 c = couleurAmbiante * albedo
           + eclairageFeu(N, V, albedo)
           + eclairageEtoiles(N, V, albedo)
           + emission;

    Color = vec4(c, 1.0);
}
