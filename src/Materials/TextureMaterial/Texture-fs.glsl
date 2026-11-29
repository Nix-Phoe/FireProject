#version 460
#extension GL_ARB_bindless_texture : require

uniform vec3 posLum;
uniform vec3 posCam;

in VTF {
    vec3 position;
    vec3 normale;
    vec2 uv;
    vec3 tangente;
    vec3 Ltan;
    vec3 Vtan;
};

layout(location = 0) out vec4 Color;
layout(bindless_sampler) uniform sampler2D tex1;
layout(bindless_sampler) uniform sampler2D tex2;
layout(bindless_sampler) uniform sampler2D tex3;

uniform float kA, kD, kS, s;
uniform vec3 couleurAmbiante, couleurDiffuse, couleurLumiere;

void main() {
    
    vec3 Nmap = texture(tex3, uv).rgb;   // chaque canal est entre 0 et 1
    Nmap = Nmap * 2.0 - 1.0;              // on remet entre -1 et 1
    vec3 N = normalize(Nmap);
    vec3 L = normalize(Ltan);       // on renormalise après interpolation
    vec3 V = normalize(Vtan);
    vec3 R = reflect(-L, N);

    vec4 texcouleur1 = texture(tex1, uv);
    vec4 texcouleur2 = texture(tex2, uv);
    
    vec3 texcouleur = mix(texcouleur1.rgb, texcouleur2.rgb, texcouleur2.a);

    float diffus   = kD * max(dot(N, L), 0.0);
    float specular = kS * pow(max(dot(R, V), 0.0), s);

    vec3 couleur = kA * couleurAmbiante + (diffus * texcouleur.rgb + specular) * couleurLumiere;
    Color = vec4(couleur, 1.0);
}