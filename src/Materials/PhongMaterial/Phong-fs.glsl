#version 460

uniform vec3 posLum;
uniform vec3 posCam;

in VTF {
    vec3 position;
    vec3 normale;
};

layout(location = 0) out vec4 Color;


uniform float kA, kD, kS, s;
uniform vec3 couleurAmbiante, couleurDiffuse, couleurLumiere;

void main() {
    vec3 N = normalize(normale);            // à renormaliser : l'interpolation raccourcit le vecteur
    vec3 L = normalize(posLum - position);
    vec3 V = normalize(posCam - position);
    vec3 R = reflect(-L, N);

    float diffus   = kD * max(dot(N, L), 0.0);
    float specular = kS * pow(max(dot(R, V), 0.0), s);

    vec3 couleur = kA * couleurAmbiante + (diffus * couleurDiffuse + specular) * couleurLumiere;
    Color = vec4(couleur, 1.0);
}