#version 460
#extension GL_ARB_bindless_texture : require

#define MAX_PARTICULES 64

layout(bindless_sampler) uniform sampler2D texScene;
layout(bindless_sampler) uniform sampler2D texProfondeur;

// Par particule : x, y (pixels), profondeur, rayon (pixels)
uniform int nbEtincelles;
uniform vec4 etincelles[MAX_PARTICULES];
uniform vec4 couleursEtincelles[MAX_PARTICULES];
uniform int nbCendres;
uniform vec4 cendres[MAX_PARTICULES];
uniform vec4 couleursCendres[MAX_PARTICULES];

in vec2 uv;

layout(location = 0) out vec4 Color;

// Disque flou centre sur la particule, nul si le decor est devant elle
float couverture(vec4 particule, float profondeurDecor) {
    if (particule.w == 0.0 || particule.z > profondeurDecor)
        return 0.0;
    float d = length(gl_FragCoord.xy - particule.xy) / particule.w;
    return exp(-d * d);
}

void main() {
    vec3 c = texture(texScene, uv).rgb;
    float profondeur = texture(texProfondeur, uv).r;

    for (int i = 0; i < nbCendres; i++)
        c = mix(c, couleursCendres[i].rgb, couverture(cendres[i], profondeur) * couleursCendres[i].a);

    for (int i = 0; i < nbEtincelles; i++)
        c += couleursEtincelles[i].rgb * couverture(etincelles[i], profondeur);

    Color = vec4(c, 1.0);
}
