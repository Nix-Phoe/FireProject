#include "PostFeu.h"
#include "Lumieres.h"
#include <cmath>
#include <cstdint>
#include <glm/gtc/constants.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>

namespace {

const int NB_ETINCELLES = 48; // au plus 64 (Particules-FS.glsl)
const int NB_CENDRES = 24;
const int ITERATIONS_FLOU = 2;

struct Particule {
    glm::vec3 position; // repere du noeud "Scene"
    float taille;
    glm::vec4 couleur;
};

// Nombre pseudo-aleatoire dans [0, 1], toujours le meme pour (i, k)
float hasard(int i, int k) {
    uint32_t n = uint32_t(i) * 73856093u ^ uint32_t(k) * 19349663u;
    n = (n << 13) ^ n;
    n = n * (n * n * 15731u + 789221u) + 1376312589u;
    return float(n & 0x7fffffffu) / float(0x7fffffff);
}

// Chaque particule renait en boucle ; a chaque cycle elle tire une nouvelle trajectoire.
// Retourne l'age (0 a 1) et la graine du cycle en cours.
float cycleDeVie(int i, float temps, float duree, int &graine) {
    float cycle = temps / duree + hasard(i, 1);
    graine = i * 1000 + int(std::floor(cycle));
    return cycle - std::floor(cycle);
}

glm::vec3 departAleatoire(int graine, float rayonMax, float hauteur) {
    float angle = glm::two_pi<float>() * hasard(graine, 2);
    float rayon = rayonMax * std::sqrt(hasard(graine, 3));
    return glm::vec3(rayon * std::cos(angle), hauteur, rayon * std::sin(angle));
}

Particule etincelle(int i, float temps) {
    float duree = 1.2f + 1.3f * hasard(i, 0);
    int graine;
    float age = cycleDeVie(i, temps, duree, graine);
    float s = age * duree;

    glm::vec3 derive(hasard(graine, 5) - 0.5f, 0.0f, hasard(graine, 6) - 0.5f);
    float vitesse = 0.9f + 1.1f * hasard(graine, 4);
    float zigzag = 0.06f * std::sin(9.0f * s + 6.28f * hasard(graine, 7));

    Particule p;
    p.position = Lumieres::positionFeu + departAleatoire(graine, 0.25f, -0.2f + 0.3f * hasard(graine, 8))
               + glm::vec3(0.0f, vitesse * s, 0.0f) + 0.5f * s * derive + glm::vec3(zigzag, 0.0f, -zigzag);
    p.taille = 0.010f;

    // Jaune clair a la naissance, puis rouge sombre en refroidissant
    glm::vec3 chaud = glm::mix(glm::vec3(1.0f, 0.85f, 0.5f), glm::vec3(1.0f, 0.3f, 0.05f), age);
    float eclat = std::pow(1.0f - age, 1.5f) * (0.7f + 0.3f * std::sin(40.0f * s + float(i)));
    p.couleur = glm::vec4(1.6f * eclat * chaud, 1.0f);
    return p;
}

Particule cendre(int i, float temps) {
    float duree = 5.0f + 3.0f * hasard(i, 0);
    int graine;
    float age = cycleDeVie(i, temps, duree, graine);
    float s = age * duree;

    float phase = 6.28f * hasard(graine, 5);
    glm::vec3 vent(0.12f, 0.0f, 0.04f);
    glm::vec3 tourbillon(0.15f * std::sin(1.3f * s + phase), 0.0f, 0.15f * std::cos(1.1f * s + phase));
    float vitesse = 0.25f + 0.2f * hasard(graine, 4);

    Particule p;
    p.position = Lumieres::positionFeu + departAleatoire(graine, 0.35f, 0.3f + 0.4f * hasard(graine, 8))
               + glm::vec3(0.0f, vitesse * s, 0.0f) + s * vent + tourbillon;
    p.taille = 0.012f + 0.01f * hasard(graine, 6);

    // Flocon encore rougeoyant au depart, puis gris eclaire par le feu
    float d = glm::length(p.position - Lumieres::positionFeu);
    glm::vec3 eclairage = Lumieres::couleurAmbiante + Lumieres::intensiteFeu() / (1.0f + 0.4f * d + 0.9f * d * d) * Lumieres::couleurFeu;
    glm::vec3 gris = glm::vec3(0.25f, 0.24f, 0.23f) * eclairage;
    glm::vec3 couleur = glm::mix(glm::vec3(1.0f, 0.35f, 0.08f), gris, glm::smoothstep(0.0f, 0.25f, age));
    float opacite = 0.85f * glm::smoothstep(0.0f, 0.08f, age) * (1.0f - glm::smoothstep(0.6f, 1.0f, age));
    p.couleur = glm::vec4(couleur, opacite);
    return p;
}

} // namespace

PostFeu::PostFeu(const std::string &name, int largeur, int hauteur) : EffectGL(name) {
    vp = new GLProgram(EffectPath + "common/Effect-VS.glsl", GL_VERTEX_SHADER);
    fpParticules = new GLProgram(EffectPath + "PostFeu/Particules-FS.glsl", GL_FRAGMENT_SHADER);
    fpLueur = new GLProgram(EffectPath + "PostFeu/Lueur-FS.glsl", GL_FRAGMENT_SHADER);
    fpFlou = new GLProgram(EffectPath + "PostFeu/Flou-FS.glsl", GL_FRAGMENT_SHADER);
    fpFinal = new GLProgram(EffectPath + "PostFeu/Final-FS.glsl", GL_FRAGMENT_SHADER);

    m_ProgramPipeline->useProgramStage(vp, GL_VERTEX_SHADER_BIT);
    m_ProgramPipeline->useProgramStage(fpFinal, GL_FRAGMENT_SHADER_BIT);
    m_ProgramPipeline->link();

    GLuint p = fpParticules->getId();
    l_PScene = glGetUniformLocation(p, "texScene");
    l_PProfondeur = glGetUniformLocation(p, "texProfondeur");
    l_NbEtincelles = glGetUniformLocation(p, "nbEtincelles");
    l_Etincelles = glGetUniformLocation(p, "etincelles");
    l_CouleursEtincelles = glGetUniformLocation(p, "couleursEtincelles");
    l_NbCendres = glGetUniformLocation(p, "nbCendres");
    l_Cendres = glGetUniformLocation(p, "cendres");
    l_CouleursCendres = glGetUniformLocation(p, "couleursCendres");

    l_LScene = glGetUniformLocation(fpLueur->getId(), "texScene");
    l_LSeuil = glGetUniformLocation(fpLueur->getId(), "seuil");

    l_FTexture = glGetUniformLocation(fpFlou->getId(), "texSource");
    l_FDirection = glGetUniformLocation(fpFlou->getId(), "direction");

    l_FinScene = glGetUniformLocation(fpFinal->getId(), "texScene");
    l_FinLueur = glGetUniformLocation(fpFinal->getId(), "texLueur");
    l_FinIntensite = glGetUniformLocation(fpFinal->getId(), "intensiteLueur");

    m_Scene = new FrameBufferObject("postFeuScene", largeur, hauteur);
    m_LueurA = new FrameBufferObject("postFeuLueurA", glm::max(largeur / 4, 1), glm::max(hauteur / 4, 1));
    m_LueurB = new FrameBufferObject("postFeuLueurB", glm::max(largeur / 4, 1), glm::max(hauteur / 4, 1));
}

void PostFeu::redimensionner(int largeur, int hauteur) {
    m_Scene->resizeFBO(largeur, hauteur);
    m_LueurA->resizeFBO(glm::max(largeur / 4, 1), glm::max(hauteur / 4, 1));
    m_LueurB->resizeFBO(glm::max(largeur / 4, 1), glm::max(hauteur / 4, 1));
}

void PostFeu::animate(const float elapsedTime) {
    m_Temps += elapsedTime * 0.001f; // elapsedTime en millisecondes
}

void PostFeu::apply(FrameBufferObject *src, FrameBufferObject *target) {
    glDisable(GL_DEPTH_TEST);

    // 1. Particules
    envoyerParticules(src->getWidth(), src->getHeight());
    glProgramUniformHandleui64ARB(fpParticules->getId(), l_PScene, src->getColorTexture()->getHandle());
    glProgramUniformHandleui64ARB(fpParticules->getId(), l_PProfondeur, src->getDepthTexture()->getHandle());
    passe(fpParticules, m_Scene);

    // 2. Lueur
    glProgramUniformHandleui64ARB(fpLueur->getId(), l_LScene, m_Scene->getColorTexture()->getHandle());
    glProgramUniform1f(fpLueur->getId(), l_LSeuil, seuilLueur);
    passe(fpLueur, m_LueurA);
    for (int i = 0; i < ITERATIONS_FLOU; i++) {
        flouter(m_LueurA, m_LueurB, glm::vec2(1.0f, 0.0f));
        flouter(m_LueurB, m_LueurA, glm::vec2(0.0f, 1.0f));
    }

    // 3. Composition et etalonnage
    glProgramUniformHandleui64ARB(fpFinal->getId(), l_FinScene, m_Scene->getColorTexture()->getHandle());
    glProgramUniformHandleui64ARB(fpFinal->getId(), l_FinLueur, m_LueurA->getColorTexture()->getHandle());
    glProgramUniform1f(fpFinal->getId(), l_FinIntensite, intensiteLueur * Lumieres::vacillement());
    passe(fpFinal, target);
}

void PostFeu::envoyerParticules(int largeur, int hauteur) {
    glm::mat4 proj = scene->camera()->getProjectionMatrix();
    glm::mat4 sceneVersEcran = proj * scene->camera()->getViewMatrix() * scene->getSceneNode()->frame()->getModelMatrix();

    auto projeter = [&](const Particule &p) {
        glm::vec4 clip = sceneVersEcran * glm::vec4(p.position, 1.0f);
        if (clip.w <= 0.0f)
            return glm::vec4(0.0f); // derriere la camera : rayon nul
        glm::vec3 ndc = glm::vec3(clip) / clip.w;
        float rayon = glm::max(p.taille * proj[1][1] * 0.5f * hauteur / clip.w, 1.0f);
        return glm::vec4((ndc.x * 0.5f + 0.5f) * largeur, (ndc.y * 0.5f + 0.5f) * hauteur, ndc.z * 0.5f + 0.5f, rayon);
    };

    std::vector<glm::vec4> ecran(NB_ETINCELLES + NB_CENDRES), couleur(NB_ETINCELLES + NB_CENDRES);
    for (int i = 0; i < NB_ETINCELLES; i++) {
        Particule p = etincelle(i, m_Temps);
        ecran[i] = projeter(p);
        couleur[i] = p.couleur;
    }
    for (int i = 0; i < NB_CENDRES; i++) {
        Particule p = cendre(i, m_Temps);
        ecran[NB_ETINCELLES + i] = projeter(p);
        couleur[NB_ETINCELLES + i] = p.couleur;
    }

    GLuint prog = fpParticules->getId();
    glProgramUniform1i(prog, l_NbEtincelles, NB_ETINCELLES);
    glProgramUniform4fv(prog, l_Etincelles, NB_ETINCELLES, glm::value_ptr(ecran[0]));
    glProgramUniform4fv(prog, l_CouleursEtincelles, NB_ETINCELLES, glm::value_ptr(couleur[0]));
    glProgramUniform1i(prog, l_NbCendres, NB_CENDRES);
    glProgramUniform4fv(prog, l_Cendres, NB_CENDRES, glm::value_ptr(ecran[NB_ETINCELLES]));
    glProgramUniform4fv(prog, l_CouleursCendres, NB_CENDRES, glm::value_ptr(couleur[NB_ETINCELLES]));
}

void PostFeu::flouter(FrameBufferObject *src, FrameBufferObject *cible, glm::vec2 direction) {
    glProgramUniformHandleui64ARB(fpFlou->getId(), l_FTexture, src->getColorTexture()->getHandle());
    glProgramUniform2fv(fpFlou->getId(), l_FDirection, 1, glm::value_ptr(direction));
    passe(fpFlou, cible);
}

// Dessine un quad plein ecran avec fp dans cible (NULL : la fenetre)
void PostFeu::passe(GLProgram *fp, FrameBufferObject *cible) {
    if (cible)
        cible->enable();

    m_ProgramPipeline->useProgramStage(fp, GL_FRAGMENT_SHADER_BIT);
    m_ProgramPipeline->bind();
    drawQuad();
    m_ProgramPipeline->release();

    if (cible)
        cible->disable();
}
