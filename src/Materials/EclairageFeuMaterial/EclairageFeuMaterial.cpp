#include "EclairageFeuMaterial.h"
#include "Node.h"
#include "Scene.h"
#include <chrono>
#include <cmath>
#include <glm/gtc/matrix_inverse.hpp>
#include <glm/gtc/type_ptr.hpp>

// Valeurs par defaut de la lumiere du feu (modifiables depuis EngineGL::init)
glm::vec3 EclairageFeuMaterial::positionFeu = glm::vec3(0.0f, 0.35f, 0.0f);
glm::vec3 EclairageFeuMaterial::couleurFeu = glm::vec3(1.0f, 0.55f, 0.2f);
float EclairageFeuMaterial::puissanceFeu = 2.2f;
glm::vec3 EclairageFeuMaterial::couleurAmbiante = glm::vec3(0.05f, 0.06f, 0.10f);
glm::vec3 EclairageFeuMaterial::directionCiel = glm::vec3(-0.4f, 1.0f, 0.3f);
glm::vec3 EclairageFeuMaterial::couleurCiel = glm::vec3(0.22f, 0.28f, 0.45f);

// Intensite du feu a l'instant t (secondes) : 1 +/- ~30 %, sans motif regulier
// visible grace a des frequences non multiples les unes des autres.
static float intensiteVacillante(float t) {
    return 1.0f + 0.15f * std::sin(7.3f * t) + 0.10f * std::sin(13.1f * t + 1.7f) + 0.07f * std::sin(23.7f * t + 0.4f);
}

// Temps global en secondes depuis le premier appel : identique pour tous les
// materiaux, independant du nombre de noeuds qui partagent un materiau.
static float tempsGlobal() {
    static const auto debut = std::chrono::steady_clock::now();
    return std::chrono::duration<float>(std::chrono::steady_clock::now() - debut).count();
}

EclairageFeuMaterial::EclairageFeuMaterial(std::string name, glm::vec3 couleur, glm::vec3 emission, float speculaire)
    : MaterialGL(name), m_Couleur(couleur), m_Emission(emission), m_Speculaire(speculaire) {

    vp = new GLProgram(MaterialPath + "EclairageFeuMaterial/EclairageFeu-VS.glsl", GL_VERTEX_SHADER);
    fp = new GLProgram(MaterialPath + "EclairageFeuMaterial/EclairageFeu-FS.glsl", GL_FRAGMENT_SHADER);

    m_ProgramPipeline->useProgramStage(vp, GL_VERTEX_SHADER_BIT);
    m_ProgramPipeline->useProgramStage(fp, GL_FRAGMENT_SHADER_BIT);

    l_View = glGetUniformLocation(vp->getId(), "View");
    l_Proj = glGetUniformLocation(vp->getId(), "Proj");
    l_Model = glGetUniformLocation(vp->getId(), "Model");
    l_NormalMatrix = glGetUniformLocation(vp->getId(), "NormalMatrix");

    l_Couleur = glGetUniformLocation(fp->getId(), "couleur");
    l_Emission = glGetUniformLocation(fp->getId(), "emission");
    l_Speculaire = glGetUniformLocation(fp->getId(), "speculaire");
    l_PosFeu = glGetUniformLocation(fp->getId(), "posFeu");
    l_CouleurFeu = glGetUniformLocation(fp->getId(), "couleurFeu");
    l_IntensiteFeu = glGetUniformLocation(fp->getId(), "intensiteFeu");
    l_PosCam = glGetUniformLocation(fp->getId(), "posCam");
    l_Ambiante = glGetUniformLocation(fp->getId(), "couleurAmbiante");
    l_TexCouleur = glGetUniformLocation(fp->getId(), "texCouleur");
    l_TexNormales = glGetUniformLocation(fp->getId(), "texNormales");
    l_AvecTextures = glGetUniformLocation(fp->getId(), "avecTextures");
    l_Repetition = glGetUniformLocation(fp->getId(), "repetition");
    l_DirCiel = glGetUniformLocation(fp->getId(), "dirCiel");
    l_CouleurCiel = glGetUniformLocation(fp->getId(), "couleurCiel");
    l_RayonBraises = glGetUniformLocation(fp->getId(), "rayonBraises");

    // La couleur du materiau ne change jamais : envoyee une seule fois
    glProgramUniform3fv(fp->getId(), l_Couleur, 1, glm::value_ptr(m_Couleur));
    glProgramUniform3fv(fp->getId(), l_Emission, 1, glm::value_ptr(m_Emission));
    glProgramUniform1f(fp->getId(), l_Speculaire, m_Speculaire);
}

EclairageFeuMaterial::~EclairageFeuMaterial() {}

void EclairageFeuMaterial::animate(Node *o, const float elapsedTime) {}

void EclairageFeuMaterial::setTextures(Texture2D *couleur, Texture2D *normales, float repetition) {
    m_TexCouleur = couleur;
    m_TexNormales = normales;
    m_Repetition = repetition;
}

void EclairageFeuMaterial::render(Node *o) {
    Scene *sc = Scene::getInstance();

    // --- Matrices (par noeud) ; l'eclairage est calcule dans le repere monde
    glm::mat4 model = o->frame()->getModelMatrix();
    glm::mat3 normalMatrix = glm::inverseTranspose(glm::mat3(model)); // correcte meme avec une echelle non uniforme
    glm::mat4 view = sc->camera()->getViewMatrix();
    glm::mat4 proj = sc->camera()->getProjectionMatrix();

    glProgramUniformMatrix4fv(vp->getId(), l_Model, 1, GL_FALSE, glm::value_ptr(model));
    glProgramUniformMatrix3fv(vp->getId(), l_NormalMatrix, 1, GL_FALSE, glm::value_ptr(normalMatrix));
    glProgramUniformMatrix4fv(vp->getId(), l_View, 1, GL_FALSE, glm::value_ptr(view));
    glProgramUniformMatrix4fv(vp->getId(), l_Proj, 1, GL_FALSE, glm::value_ptr(proj));

    // --- Lumiere du feu : position exprimee dans le repere "Scene" -> monde
    //     (suit la scene quand on la tourne au trackball)
    glm::vec3 posFeuMonde = glm::vec3(sc->getSceneNode()->frame()->getModelMatrix() * glm::vec4(positionFeu, 1.0f));
    glm::vec3 posCamMonde = glm::vec3(sc->camera()->frame()->getModelMatrix()[3]);

    glProgramUniform3fv(fp->getId(), l_PosFeu, 1, glm::value_ptr(posFeuMonde));
    glProgramUniform3fv(fp->getId(), l_PosCam, 1, glm::value_ptr(posCamMonde));
    glProgramUniform3fv(fp->getId(), l_CouleurFeu, 1, glm::value_ptr(couleurFeu));
    glProgramUniform3fv(fp->getId(), l_Ambiante, 1, glm::value_ptr(couleurAmbiante));
    glProgramUniform1f(fp->getId(), l_IntensiteFeu, puissanceFeu * intensiteVacillante(tempsGlobal()));

    glm::vec3 dirCielMonde = glm::normalize(glm::mat3(sc->getSceneNode()->frame()->getModelMatrix()) * directionCiel);
    glProgramUniform3fv(fp->getId(), l_DirCiel, 1, glm::value_ptr(dirCielMonde));
    glProgramUniform3fv(fp->getId(), l_CouleurCiel, 1, glm::value_ptr(couleurCiel));
    glProgramUniform1f(fp->getId(), l_RayonBraises, rayonBraises);

    bool avecTextures = m_TexCouleur && m_TexNormales;
    glProgramUniform1i(fp->getId(), l_AvecTextures, avecTextures);
    if (avecTextures) {
        glProgramUniformHandleui64ARB(fp->getId(), l_TexCouleur, m_TexCouleur->getHandle());
        glProgramUniformHandleui64ARB(fp->getId(), l_TexNormales, m_TexNormales->getHandle());
        glProgramUniform1f(fp->getId(), l_Repetition, m_Repetition);
    }

    m_ProgramPipeline->bind();
    o->drawGeometry(GL_TRIANGLES);
    m_ProgramPipeline->release();
}
