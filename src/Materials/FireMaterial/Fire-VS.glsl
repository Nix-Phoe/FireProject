#version 460

// Vertex shader de la flamme : place le quad dans la scene et transmet
// ses coordonnees de texture au fragment shader (remplacent fragCoord/iResolution).

uniform mat4 Model;
uniform mat4 View;
uniform mat4 Proj;

out gl_PerVertex {
    vec4 gl_Position;
    float gl_PointSize;
    float gl_ClipDistance[];
};

layout(location = 0) in vec3 Position;
layout(location = 3) in vec3 texCoord; // UV du modele (Quad.obj : 0..1)

out vec2 uv;
out float face; // 0 quand le quad est vu par la tranche

void main() {
    gl_Position = Proj * View * Model * vec4(Position, 1.0);
    uv = texCoord.xy;

    mat4 ModelView = View * Model;
    vec3 normale = normalize(mat3(ModelView) * vec3(0.0, 0.0, 1.0));
    face = abs(dot(normale, normalize((ModelView * vec4(Position, 1.0)).xyz)));
}
