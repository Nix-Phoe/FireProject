#include "Lumieres.h"
#include "Scene.h"
#include <chrono>
#include <cmath>
#include <glm/gtc/type_ptr.hpp>

namespace {

float tempsGlobal() {
    static const auto debut = std::chrono::steady_clock::now();
    return std::chrono::duration<float>(std::chrono::steady_clock::now() - debut).count();
}

// Les lumieres suivent la scene quand on la tourne au trackball
glm::mat4 sceneVersMonde() {
    return Scene::getInstance()->getSceneNode()->frame()->getModelMatrix();
}

} // namespace

// Sinus de frequences non multiples : le vacillement ne montre pas de motif regulier
float Lumieres::vacillement() {
    float t = tempsGlobal();
    return 1.0f + 0.15f * std::sin(7.3f * t) + 0.10f * std::sin(13.1f * t + 1.7f) + 0.07f * std::sin(23.7f * t + 0.4f);
}

float Lumieres::intensiteFeu() {
    return puissanceFeu * vacillement();
}

glm::vec3 Lumieres::positionFeuMonde() {
    return glm::vec3(sceneVersMonde() * glm::vec4(positionFeu, 1.0f));
}

void UniformsLumieres::localiser(GLuint programme) {
    m_Programme = programme;
    l_PosCam = glGetUniformLocation(programme, "posCam");
    l_PosFeu = glGetUniformLocation(programme, "posFeu");
    l_CouleurFeu = glGetUniformLocation(programme, "couleurFeu");
    l_IntensiteFeu = glGetUniformLocation(programme, "intensiteFeu");
    l_CouleurAmbiante = glGetUniformLocation(programme, "couleurAmbiante");
    l_DirEtoiles = glGetUniformLocation(programme, "dirEtoiles");
    l_CouleurEtoiles = glGetUniformLocation(programme, "couleurEtoiles");
}

void UniformsLumieres::envoyer() const {
    glm::vec3 posCam = glm::vec3(Scene::getInstance()->camera()->frame()->getModelMatrix()[3]);
    glm::vec3 posFeu = Lumieres::positionFeuMonde();
    glm::vec3 dirEtoiles = glm::normalize(glm::mat3(sceneVersMonde()) * Lumieres::directionEtoiles);

    glProgramUniform3fv(m_Programme, l_PosCam, 1, glm::value_ptr(posCam));
    glProgramUniform3fv(m_Programme, l_PosFeu, 1, glm::value_ptr(posFeu));
    glProgramUniform3fv(m_Programme, l_CouleurFeu, 1, glm::value_ptr(Lumieres::couleurFeu));
    glProgramUniform1f(m_Programme, l_IntensiteFeu, Lumieres::intensiteFeu());
    glProgramUniform3fv(m_Programme, l_CouleurAmbiante, 1, glm::value_ptr(Lumieres::couleurAmbiante));
    glProgramUniform3fv(m_Programme, l_DirEtoiles, 1, glm::value_ptr(dirEtoiles));
    glProgramUniform3fv(m_Programme, l_CouleurEtoiles, 1, glm::value_ptr(Lumieres::couleurEtoiles));
}
