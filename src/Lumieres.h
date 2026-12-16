#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>

// Lumieres de la scene. Positions et directions dans le repere du noeud "Scene".
namespace Lumieres {
inline glm::vec3 positionFeu(0.0f);
inline glm::vec3 couleurFeu(1.0f);
inline float puissanceFeu = 1.0f;
inline glm::vec3 couleurAmbiante(0.0f);
inline glm::vec3 directionEtoiles(0.0f, 1.0f, 0.0f);
inline glm::vec3 couleurEtoiles(0.0f);

float vacillement(); // facteur autour de 1 qui varie avec le temps
float intensiteFeu(); // puissanceFeu * vacillement()
glm::vec3 positionFeuMonde();
} // namespace Lumieres

// Envoie les lumieres, en repere monde, aux uniforms de meme nom d'un programme :
// posCam, posFeu, couleurFeu, intensiteFeu, couleurAmbiante, dirEtoiles, couleurEtoiles.
class UniformsLumieres {
public:
    void localiser(GLuint programme);
    void envoyer() const;

private:
    GLuint m_Programme = 0;
    GLint l_PosCam, l_PosFeu, l_CouleurFeu, l_IntensiteFeu, l_CouleurAmbiante, l_DirEtoiles, l_CouleurEtoiles;
};
