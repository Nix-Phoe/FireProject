#version 460
#extension GL_ARB_bindless_texture : require

layout(bindless_sampler) uniform sampler2D myFBO;

in vec2 uv;

layout(location = 0) out vec4 Color;

void main() {
    vec3 c = texture(myFBO, uv).rgb;

    Color = vec4(c.rgb, 1.0);
}