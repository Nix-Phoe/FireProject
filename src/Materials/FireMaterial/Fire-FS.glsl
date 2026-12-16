#version 460

// Source : Shadertoy "Fire Flame shader" (ressources du projet IMN305),
//          bruit 2D d'Inigo Quilez (hash, noise).
// Adaptations : uv du quad et uniform temps a la place de fragCoord et iTime,
// une seule flamme au lieu de cinq, langues qui ondulent, degrade plus orange,
// fondu a la base et par la tranche, sortie prevue pour un melange additif.

in vec2 uv;
in float face;

uniform float temps; // secondes

layout(location = 0) out vec4 Color;

vec2 hash(vec2 p) {
    p = vec2(dot(p, vec2(127.1, 311.7)),
             dot(p, vec2(269.5, 183.3)));
    return -1.0 + 2.0 * fract(sin(p) * 43758.5453123);
}

float noise(vec2 p) {
    const float K1 = 0.366025404; // (sqrt(3)-1)/2
    const float K2 = 0.211324865; // (3-sqrt(3))/6

    vec2 i = floor(p + (p.x + p.y) * K1);
    vec2 a = p - i + (i.x + i.y) * K2;
    vec2 o = (a.x > a.y) ? vec2(1.0, 0.0) : vec2(0.0, 1.0);
    vec2 b = a - o + K2;
    vec2 c = a - 1.0 + 2.0 * K2;

    vec3 h = max(0.5 - vec3(dot(a, a), dot(b, b), dot(c, c)), 0.0);
    vec3 n = h * h * h * h * vec3(dot(a, hash(i + 0.0)), dot(b, hash(i + o)), dot(c, hash(i + 1.0)));

    return dot(n, vec3(70.0));
}

// 4 octaves de bruit, resultat dans ~[0,1]
float fbm(vec2 p) {
    mat2 m = mat2(1.6, 1.2, -1.2, 1.6);
    float f = 0.5000 * noise(p); p = m * p;
    f += 0.2500 * noise(p); p = m * p;
    f += 0.1250 * noise(p); p = m * p;
    f += 0.0625 * noise(p);
    return 0.5 + 0.5 * f;
}

void main() {
    vec2 q = vec2(uv.x - 0.5, 2.0 * uv.y - 0.25);
    q.x += 0.22 * noise(vec2(q.y * 1.7 - 2.2 * temps, 0.7 * temps)) * uv.y * 2.0;

    // Bruit qui monte, puis silhouette en goutte deformee par ce bruit
    float n = fbm(q - vec2(0.0, 3.0 * temps));
    float c = 1.0 - 16.0 * pow(max(0.0, length(q * vec2(1.8 + q.y * 1.5, 0.75)) - n * max(0.0, q.y + 0.25)), 1.2);
    float c1 = clamp(n * c * (1.5 - pow(2.5 * uv.y, 4.0)), 0.0, 1.0);

    // Rouge, orange, jaune puis blanc au coeur
    vec3 col = vec3(1.5 * c1, 1.4 * c1 * c1, c1 * c1 * c1 * c1);

    float a = clamp(c * (1.0 - pow(uv.y, 3.0)), 0.0, 1.0);
    float fondu = smoothstep(0.1, 0.6, face) * smoothstep(0.1, 0.2, uv.y);

    Color = vec4(col * a * fondu, 1.0);
}
