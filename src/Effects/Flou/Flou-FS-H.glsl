#version 460
#extension GL_ARB_bindless_texture : require

layout(bindless_sampler) uniform sampler2D myFBO;

in vec2 uv;
layout(location = 0) out vec4 Color;

void main() {
    ivec2 tSizeInt = textureSize(myFBO, 0);
    vec2 tSize = vec2(tSizeInt);

    int k = 9;
    vec3 somme = vec3(0.0);

    for (int i = -k/2; i <= k/2; i++) {
        vec2 decalage = vec2(float(i) / tSize.x, 0.0);   // seulement sur X
        somme += texture(myFBO, uv + decalage).rgb;
    }

    Color = vec4(somme / float(k), 1.0);
}