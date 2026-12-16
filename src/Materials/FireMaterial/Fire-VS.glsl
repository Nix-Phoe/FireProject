#version 460

uniform mat4 Model;
uniform mat4 View;
uniform mat4 Proj;

out gl_PerVertex {
    vec4 gl_Position;
    float gl_PointSize;
    float gl_ClipDistance[];
};

layout(location = 0) in vec3 Position;
layout(location = 3) in vec3 TexCoord;

out vec2 uv;
out float face; // proche de 0 quand le quad est vu par la tranche

void main() {
    mat4 ModelView = View * Model;
    vec4 positionVue = ModelView * vec4(Position, 1.0);
    vec3 normale = normalize(mat3(ModelView) * vec3(0.0, 0.0, 1.0));

    uv = TexCoord.xy;
    face = abs(dot(normale, normalize(positionVue.xyz)));
    gl_Position = Proj * positionVue;
}
