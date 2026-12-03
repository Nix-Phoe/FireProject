#version 460

// Passe la position et la normale en repere monde au fragment shader.

uniform mat4 Model;
uniform mat4 View;
uniform mat4 Proj;
uniform mat3 NormalMatrix; // transposee de l'inverse de Model (calculee en C++)

out gl_PerVertex {
    vec4 gl_Position;
    float gl_PointSize;
    float gl_ClipDistance[];
};

out VTF {
    vec3 positionMonde;
    vec3 normaleMonde;
};

layout(location = 0) in vec3 Position;
layout(location = 2) in vec3 Normale;

void main() {
    vec4 pMonde = Model * vec4(Position, 1.0);
    positionMonde = pMonde.xyz;
    normaleMonde = NormalMatrix * Normale;
    gl_Position = Proj * View * pMonde;
}
