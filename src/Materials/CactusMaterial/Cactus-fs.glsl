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
layout(bindless_sampler) uniform sampler2D tCouleur;
layout(bindless_sampler) uniform sampler2D tNormales;
layout(bindless_sampler) uniform sampler2D tAlpha;
layout(bindless_sampler) uniform sampler2D tTranslucidite;
uniform float kD, kS, brillance, kTranslucidite;

// Lumieres
uniform vec3 posCam;
uniform vec3 posFeu;
uniform vec3 couleurFeu;
uniform float intensiteFeu;
uniform vec3 couleurAmbiante;
uniform vec3 dirEtoiles;
uniform vec3 couleurEtoiles;

// Modele de Phong : diffus + speculaire autour du reflet de L
vec3 phong(vec3 N, vec3 L, vec3 V, vec3 albedo) {
    float diffus = kD * max(dot(N, L), 0.0);
    float spec = kS * pow(max(dot(reflect(-L, N), V), 0.0), brillance) * step(0.0, dot(N, L));
    return diffus * albedo + spec;
}

void main() {
    if (texture(tAlpha, uv).r < 0.5)
        discard;

    // Feuilles fines vues des deux cotes : la normale fait face a la camera
    vec3 normale = gl_FrontFacing ? normaleMonde : -normaleMonde;
    mat3 TBN = mat3(normalize(tangenteMonde), normalize(bitangenteMonde), normalize(normale));
    vec3 N = normalize(TBN * (texture(tNormales, uv).rgb * 2.0 - 1.0));

    vec3 V = normalize(posCam - positionMonde);
    vec3 albedo = texture(tCouleur, uv).rgb;

    vec3 versFeu = posFeu - positionMonde;
    float d = length(versFeu);
    vec3 L = versFeu / d;
    vec3 lumiereFeu = intensiteFeu / (1.0 + 0.4 * d + 0.9 * d * d) * couleurFeu;

    // Lumiere du feu qui traverse la feuille quand elle est eclairee par derriere
    float transmise = kTranslucidite * texture(tTranslucidite, uv).r * max(dot(-N, L), 0.0);

    vec3 c = couleurAmbiante * albedo
           + lumiereFeu * (phong(N, L, V, albedo) + transmise * albedo)
           + couleurEtoiles * phong(N, dirEtoiles, V, albedo);

    Color = vec4(c, 1.0);
}
