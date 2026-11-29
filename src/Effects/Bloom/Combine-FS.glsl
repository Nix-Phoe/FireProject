#version 460
#extension GL_ARB_bindless_texture : require

layout(bindless_sampler) uniform sampler2D texSrc;
layout(bindless_sampler) uniform sampler2D texBloom;
uniform float intensite;

in vec2 uv;
layout(location = 0) out vec4 Color;

void main() {
    vec3 original = texture(texSrc, uv).rgb;
    vec3 bloom = texture(texBloom, uv).rgb;

    Color = vec4(original + bloom * intensite, 1.0);
}