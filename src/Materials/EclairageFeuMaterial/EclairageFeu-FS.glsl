#version 460

// Eclairage par la lumiere ponctuelle du feu (diffus + speculaire Blinn-Phong,
// attenuee avec la distance), lumiere ambiante de nuit et emission propre.

in VTF {
    vec3 positionMonde;
    vec3 normaleMonde;
};

layout(location = 0) out vec4 Color;

uniform vec3 couleur;          // couleur diffuse de l'objet
uniform vec3 emission;         // lumiere emise par l'objet lui-meme (braises)
uniform float speculaire;      // force du reflet

uniform vec3 posFeu;           // position du feu (monde)
uniform vec3 couleurFeu;
uniform float intensiteFeu;    // vacille au cours du temps (envoyee par le C++)
uniform vec3 posCam;           // position de la camera (monde)
uniform vec3 couleurAmbiante;  // lumiere de la nuit

void main() {
    vec3 N = normalize(normaleMonde);
    vec3 versFeu = posFeu - positionMonde;
    float d = length(versFeu);
    vec3 L = versFeu / d;
    vec3 V = normalize(posCam - positionMonde);
    vec3 H = normalize(L + V);

    // Attenuation : la lumiere du feu decroit vite avec la distance
    float attenuation = 1.0 / (1.0 + 0.5 * d + 0.5 * d * d);

    float diffus = max(dot(N, L), 0.0);
    float spec = speculaire * pow(max(dot(N, H), 0.0), 32.0) * step(0.0, dot(N, L));

    vec3 lumiereFeu = intensiteFeu * attenuation * couleurFeu;

    vec3 c = couleurAmbiante * couleur
           + lumiereFeu * (diffus * couleur + spec)
           + emission * intensiteFeu;

    Color = vec4(c, 1.0);
}
