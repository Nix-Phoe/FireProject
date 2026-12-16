#include "EclairageFeuMaterial.h"
#include "Node.h"
#include <chrono>
#include <cmath>
#include <glm/gtc/matrix_inverse.hpp>
#include <glm/gtc/type_ptr.hpp>

LumieresScene EclairageFeuMaterial::lumieres;

// Sinus de frequences non multiples : le vacillement ne montre pas de motif regulier
static float intensiteVacillante(float t) {
    return 1.0f + 0.15f * std::sin(7.3f * t) + 0.10f * std::sin(13.1f * t + 1.7f) + 0.07f * std::sin(23.7f * t + 0.4f);
}

static float tempsGlobal() {
    static const auto debut = std::chrono::steady_clock::now();
    return std::chrono::duration<float>(std::chrono::steady_clock::now() - debut).count();
}

EclairageFeuMaterial::EclairageFeuMaterial(const std::string &name, const std::string &fichierCouleur,
                                           const std::string &fichierNormales)
    : MaterialGL(name), m_TexCouleur(fichierCouleur), m_TexNormales(fichierNormales) {

    vp = new GLProgram(MaterialPath + "EclairageFeuMaterial/EclairageFeu-VS.glsl", GL_VERTEX_SHADER);
    fp = new GLProgram(MaterialPath + "EclairageFeuMaterial/EclairageFeu-FS.glsl", GL_FRAGMENT_SHADER);

    m_ProgramPipeline->useProgramStage(vp, GL_VERTEX_SHADER_BIT);
    m_ProgramPipeline->useProgramStage(fp, GL_FRAGMENT_SHADER_BIT);

    l_Model = glGetUniformLocation(vp->getId(), "Model");
    l_View = glGetUniformLocation(vp->getId(), "View");
    l_Proj = glGetUniformLocation(vp->getId(), "Proj");
    l_NormalMatrix = glGetUniformLocation(vp->getId(), "NormalMatrix");

    l_TexCouleur = glGetUniformLocation(fp->getId(), "texCouleur");
    l_TexNormales = glGetUniformLocation(fp->getId(), "texNormales");
    l_Teinte = glGetUniformLocation(fp->getId(), "teinte");
    l_Repetition = glGetUniformLocation(fp->getId(), "repetition");
    l_Speculaire = glGetUniformLocation(fp->getId(), "speculaire");
    l_RayonBraises = glGetUniformLocation(fp->getId(), "rayonBraises");
    l_CouleurBraises = glGetUniformLocation(fp->getId(), "couleurBraises");

    l_PosCam = glGetUniformLocation(fp->getId(), "posCam");
    l_PosFeu = glGetUniformLocation(fp->getId(), "posFeu");
    l_CouleurFeu = glGetUniformLocation(fp->getId(), "couleurFeu");
    l_IntensiteFeu = glGetUniformLocation(fp->getId(), "intensiteFeu");
    l_CouleurAmbiante = glGetUniformLocation(fp->getId(), "couleurAmbiante");
    l_DirEtoiles = glGetUniformLocation(fp->getId(), "dirEtoiles");
    l_CouleurEtoiles = glGetUniformLocation(fp->getId(), "couleurEtoiles");
}

void EclairageFeuMaterial::render(Node *o) {
    envoyerTransformations(o);
    envoyerSurface();
    envoyerLumieres();

    m_ProgramPipeline->bind();
    o->drawGeometry(GL_TRIANGLES);
    m_ProgramPipeline->release();
}

void EclairageFeuMaterial::envoyerTransformations(Node *o) {
    glm::mat4 model = o->frame()->getModelMatrix();
    glm::mat3 normalMatrix = glm::inverseTranspose(glm::mat3(model));
    glm::mat4 view = scene->camera()->getViewMatrix();
    glm::mat4 proj = scene->camera()->getProjectionMatrix();

    glProgramUniformMatrix4fv(vp->getId(), l_Model, 1, GL_FALSE, glm::value_ptr(model));
    glProgramUniformMatrix3fv(vp->getId(), l_NormalMatrix, 1, GL_FALSE, glm::value_ptr(normalMatrix));
    glProgramUniformMatrix4fv(vp->getId(), l_View, 1, GL_FALSE, glm::value_ptr(view));
    glProgramUniformMatrix4fv(vp->getId(), l_Proj, 1, GL_FALSE, glm::value_ptr(proj));
}

void EclairageFeuMaterial::envoyerSurface() {
    glProgramUniformHandleui64ARB(fp->getId(), l_TexCouleur, m_TexCouleur.getHandle());
    glProgramUniformHandleui64ARB(fp->getId(), l_TexNormales, m_TexNormales.getHandle());
    glProgramUniform3fv(fp->getId(), l_Teinte, 1, glm::value_ptr(teinte));
    glProgramUniform1f(fp->getId(), l_Repetition, repetition);
    glProgramUniform1f(fp->getId(), l_Speculaire, speculaire);
    glProgramUniform1f(fp->getId(), l_RayonBraises, rayonBraises);
    glProgramUniform3fv(fp->getId(), l_CouleurBraises, 1, glm::value_ptr(couleurBraises));
}

void EclairageFeuMaterial::envoyerLumieres() {
    // Les lumieres suivent la scene quand on la tourne au trackball
    glm::mat4 sceneVersMonde = scene->getSceneNode()->frame()->getModelMatrix();
    glm::vec3 posFeu = glm::vec3(sceneVersMonde * glm::vec4(lumieres.positionFeu, 1.0f));
    glm::vec3 dirEtoiles = glm::normalize(glm::mat3(sceneVersMonde) * lumieres.directionEtoiles);
    glm::vec3 posCam = glm::vec3(scene->camera()->frame()->getModelMatrix()[3]);

    glProgramUniform3fv(fp->getId(), l_PosCam, 1, glm::value_ptr(posCam));
    glProgramUniform3fv(fp->getId(), l_PosFeu, 1, glm::value_ptr(posFeu));
    glProgramUniform3fv(fp->getId(), l_CouleurFeu, 1, glm::value_ptr(lumieres.couleurFeu));
    glProgramUniform1f(fp->getId(), l_IntensiteFeu, lumieres.puissanceFeu * intensiteVacillante(tempsGlobal()));
    glProgramUniform3fv(fp->getId(), l_CouleurAmbiante, 1, glm::value_ptr(lumieres.couleurAmbiante));
    glProgramUniform3fv(fp->getId(), l_DirEtoiles, 1, glm::value_ptr(dirEtoiles));
    glProgramUniform3fv(fp->getId(), l_CouleurEtoiles, 1, glm::value_ptr(lumieres.couleurEtoiles));
}
