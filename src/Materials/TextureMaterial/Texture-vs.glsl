#version 460

uniform mat4 Model;
uniform mat4 View;
uniform mat4 Proj;
uniform vec3 posLum;
uniform vec3 posCam;


out gl_PerVertex {
    vec4 gl_Position;
    float gl_PointSize;
    float gl_ClipDistance[];
};

// Couleur finale calculee par sommet, envoyee au fragment shader
out VTF {
    vec3 position;   // position dans le repère objet
    vec3 normale;
    vec2 uv;
    vec3 tangente;
    vec3 Ltan;
    vec3 Vtan;
    
};

layout(location = 0) in vec3 Position;
layout(location = 2) in vec3 Normale;
//Pour la texture:
layout(location = 3) in vec3 Texture;
//Partie 1: sur la tangente
layout(location = 4) in vec4 Tangente;


void main() {
    gl_Position = Proj * View * Model * vec4(Position, 1.0);
    position = Position;
    normale  = Normale;

    uv = Texture.xy;
    tangente = Tangente.xyz;

    vec3 N = normalize(normale);            // à renormaliser : l'interpolation raccourcit le vecteur
    vec3 T = normalize(tangente);
    vec3 B = cross(N, T);

    mat3 TBN = mat3(T, B, N);
    mat3 invTBN = transpose(TBN);

    vec3 L = posLum - Position;
    vec3 V = posCam - Position;

    Ltan = invTBN * L;
    Vtan = invTBN * V;

}
