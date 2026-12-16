#version 460
#extension GL_ARB_bindless_texture : require

layout(bindless_sampler) uniform sampler2D texScene;
uniform float seuil;

in vec2 uv;

layout(location = 0) out vec4 Color;

// Garde les zones claires et chaudes (flammes, braises, etincelles).
// La cible est 4 fois plus petite : 4 lectures bilineaires couvrent les 4 x 4 pixels sources.
void main() {
    vec2 texel = 1.0 / vec2(textureSize(texScene, 0));
    vec3 c = 0.25 * (texture(texScene, uv + texel * vec2(-1.0, -1.0)).rgb
                   + texture(texScene, uv + texel * vec2( 1.0, -1.0)).rgb
                   + texture(texScene, uv + texel * vec2(-1.0,  1.0)).rgb
                   + texture(texScene, uv + texel * vec2( 1.0,  1.0)).rgb);

    float luminance = dot(c, vec3(0.2126, 0.7152, 0.0722));
    float chaleur = smoothstep(0.0, 0.3, c.r - c.b);

    Color = vec4(c * smoothstep(seuil, seuil + 0.3, luminance) * chaleur, 1.0);
}
