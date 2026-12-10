#version 460

// ---------------------------------------------------------------------------
// Flamme procedurale animee.
// Source : Shadertoy "Fire Flame shader" (liste de ressources du projet IMN305),
//          bruit simplex 2D d'Inigo Quilez (hash, noise).
// Modifications par rapport a l'original :
//  - mainImage(fragColor, fragCoord) -> main() + sortie Color
//  - fragCoord / iResolution -> uv du quad (0..1), recu du vertex shader
//  - iTime -> uniform temps (secondes, envoye par FireMaterial::animate)
//  - une seule flamme centree au lieu de 5 cote a cote (q.x *= 5., mod(q.x,1.))
//  - ondulation des langues, degrade plus orange, fondu a la base et par la tranche
//  - alpha borne a [0,1] ; le fond noir devient invisible grace au melange
//    additif (GL_ONE, GL_ONE) active dans FireMaterial::render
// ---------------------------------------------------------------------------

layout(location = 0) out vec4 Color;

in vec2 uv;           // coordonnees de texture du quad (0..1)
in float face;
uniform float temps;  // temps ecoule en secondes

// procedural noise from IQ
vec2 hash(vec2 p) {
    p = vec2(dot(p, vec2(127.1, 311.7)),
             dot(p, vec2(269.5, 183.3)));
    return -1.0 + 2.0 * fract(sin(p) * 43758.5453123);
}

float noise(in vec2 p) {
    const float K1 = 0.366025404; // (sqrt(3)-1)/2;
    const float K2 = 0.211324865; // (3-sqrt(3))/6;

    vec2 i = floor(p + (p.x + p.y) * K1);

    vec2 a = p - i + (i.x + i.y) * K2;
    vec2 o = (a.x > a.y) ? vec2(1.0, 0.0) : vec2(0.0, 1.0);
    vec2 b = a - o + K2;
    vec2 c = a - 1.0 + 2.0 * K2;

    vec3 h = max(0.5 - vec3(dot(a, a), dot(b, b), dot(c, c)), 0.0);

    vec3 n = h * h * h * h * vec3(dot(a, hash(i + 0.0)), dot(b, hash(i + o)), dot(c, hash(i + 1.0)));

    return dot(n, vec3(70.0));
}

// Somme de 4 octaves de bruit (fractional Brownian motion), resultat dans ~[0,1]
float fbm(vec2 p) {
    float f;
    mat2 m = mat2(1.6, 1.2, -1.2, 1.6);
    f  = 0.5000 * noise(p); p = m * p;
    f += 0.2500 * noise(p); p = m * p;
    f += 0.1250 * noise(p); p = m * p;
    f += 0.0625 * noise(p); p = m * p;
    f = 0.5 + 0.5 * f;
    return f;
}

void main() {
    vec2 q = uv;
    q.y *= 2.0;

    float strength = 1.0;                          // original : floor(q.x+1.) (5 flammes)
    float T3 = max(3.0, 1.25 * strength) * temps;  // vitesse de montee du bruit
    q.x -= 0.5;                                    // original : mod(q.x,1.)-0.5
    q.y -= 0.25;
    q.x += 0.22 * noise(vec2(q.y * 1.7 - 2.2 * temps, 0.7 * temps)) * uv.y * 2.0; // langues qui ondulent

    // Bruit qui defile vers le haut -> forme turbulente de la flamme
    float n = fbm(strength * q - vec2(0.0, T3));

    // Silhouette : goutte etiree, deformee par le bruit (plus fort en haut)
    float c = 1.0 - 16.0 * pow(max(0.0, length(q * vec2(1.8 + q.y * 1.5, 0.75)) - n * max(0.0, q.y + 0.25)), 1.2);
    float c1 = n * c * (1.5 - pow(2.50 * uv.y, 4.0));
    c1 = clamp(c1, 0.0, 1.0);

    // Degrade de couleur : rouge -> orange -> jaune -> blanc au coeur
    vec3 col = vec3(1.5 * c1, 1.4 * c1 * c1, c1 * c1 * c1 * c1);

    // Attenuation vers le haut du quad
    float a = clamp(c * (1.0 - pow(uv.y, 3.0)), 0.0, 1.0);

    Color = vec4(col * a * smoothstep(0.1, 0.6, face) * smoothstep(0.1, 0.2, uv.y), 1.0); // noir = rien n'est ajoute (melange additif)
}
