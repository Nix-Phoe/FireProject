#version 460
#extension GL_ARB_bindless_texture : require

layout(bindless_sampler) uniform sampler2D myFBO;
uniform float seuil;

in vec2 uv;
layout(location = 0) out vec4 Color;

void main() {
    vec3 c = texture(myFBO, uv).rgb;
    float luminance = length(c);   // intensité approximative du pixel

    if (luminance > seuil)
        Color = vec4(c, 1.0);
    else
        Color = vec4(0.0, 0.0, 0.0, 1.0);   // pas lumineux → noir
}