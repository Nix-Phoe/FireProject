#version 460

uniform mat4 Model;
uniform mat4 View;
uniform mat4 Proj;
uniform mat3 NormalMatrix;

out gl_PerVertex {
    vec4 gl_Position;
    float gl_PointSize;
    float gl_ClipDistance[];
};

out VTF {
    vec3 positionMonde;
    vec3 positionLocale;
    vec3 normaleMonde;
    vec3 tangenteMonde;
    vec3 bitangenteMonde;
    vec2 uv;
};

layout(location = 0) in vec3 Position;
layout(location = 2) in vec3 Normale;
layout(location = 3) in vec3 TexCoord;
layout(location = 4) in vec4 Tangente;

void main() {
    vec4 pMonde = Model * vec4(Position, 1.0);

    positionMonde = pMonde.xyz;
    positionLocale = Position;
    normaleMonde = NormalMatrix * Normale;
    tangenteMonde = mat3(Model) * Tangente.xyz;
    bitangenteMonde = cross(normaleMonde, tangenteMonde) * Tangente.w;
    uv = vec2(TexCoord.x, 1.0 - TexCoord.y); // stb charge les images de haut en bas

    gl_Position = Proj * View * pMonde;
}
