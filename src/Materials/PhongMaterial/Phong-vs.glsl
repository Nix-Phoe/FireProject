#version 460

uniform mat4 Model;
uniform mat4 View;
uniform mat4 Proj;



out gl_PerVertex {
    vec4 gl_Position;
    float gl_PointSize;
    float gl_ClipDistance[];
};

// Couleur finale calculee par sommet, envoyee au fragment shader
out VTF {
    vec3 position;   // position dans le repère objet
    vec3 normale;
};

layout(location = 0) in vec3 Position;
layout(location = 2) in vec3 Normale;



void main() {
    gl_Position = Proj * View * Model * vec4(Position, 1.0);
    position = Position;
    normale  = Normale;
}
