#version 460
#extension GL_ARB_bindless_texture : require

layout(bindless_sampler) uniform sampler2D texSource;
uniform vec2 direction; // (1, 0) horizontal ou (0, 1) vertical

in vec2 uv;

layout(location = 0) out vec4 Color;

const float POIDS[5] = float[](0.227027, 0.1945946, 0.1216216, 0.054054, 0.016216);
const float ECART = 3.0; // texels entre deux lectures : elargit le flou

// Flou gaussien a 9 lectures dans une direction
void main() {
    vec2 pas = ECART * direction / vec2(textureSize(texSource, 0));

    vec3 c = POIDS[0] * texture(texSource, uv).rgb;
    for (int i = 1; i < 5; i++)
        c += POIDS[i] * (texture(texSource, uv + i * pas).rgb + texture(texSource, uv - i * pas).rgb);

    Color = vec4(c, 1.0);
}
