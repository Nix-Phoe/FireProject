#version 460
#extension GL_ARB_bindless_texture : require

in VTF {
    vec3 position;
    vec2 vTexCoord;
};

layout(location = 0) out vec4 Color;

layout(bindless_sampler) uniform sampler2D skyTexture;
uniform bool uUseEquirectangular;
uniform float uExposure;

const float INV_PI = 0.31830988618;
const float INV_TWO_PI = 0.15915494309;

vec2 dirToEquirectUV(vec3 dir) {
    vec3 d = normalize(dir);
    float u = atan(d.z, d.x) * INV_TWO_PI + 0.5;
    float v = asin(clamp(d.y, -1.0, 1.0)) * INV_PI + 0.5;
    return vec2(u, v);
}

void main() {
    vec2 uv = uUseEquirectangular ? dirToEquirectUV(position) : vTexCoord;
    vec3 skyColor = texture(skyTexture, uv).rgb * uExposure;
    Color = vec4(skyColor, 1.0);
}