#version 460

uniform mat4 Model;
uniform mat4 View;
uniform mat4 Proj;

out gl_PerVertex {
    vec4 gl_Position;
    float gl_PointSize;
    float gl_ClipDistance[];
};

out VTF {
    vec3 position;
    vec2 vTexCoord;
};

layout(location = 0) in vec3 Position;
layout(location = 3) in vec3 Texture;


void main() {
    position = Position;
    vTexCoord = Texture.xy;

    // Retire la translation de la vue si la caméra se déplace dans la scène
    mat4 viewNoTranslation = mat4(mat3(View));
    vec4 clipPos = Proj * viewNoTranslation * Model * vec4(position, 1.0);

    // Place le ciel à la profondeur maximale (z = w)
    gl_Position = clipPos.xyww;
}
