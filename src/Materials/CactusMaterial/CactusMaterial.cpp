#include "CactusMaterial.h"
#include "Node.h"
#include <glm/gtc/matrix_inverse.hpp>
#include <glm/gtc/type_ptr.hpp>

CactusMaterial::CactusMaterial(const std::string &name, const std::string &fichierCouleur, const std::string &fichierNormales,
                               const std::string &fichierAlpha, const std::string &fichierTranslucidite)
    : MaterialGL(name), m_TexCouleur(fichierCouleur), m_TexNormales(fichierNormales), m_TexAlpha(fichierAlpha),
      m_TexTranslucidite(fichierTranslucidite) {

    // Meme vertex shader que EclairageFeuMaterial : positions et repere tangent en monde
    vp = new GLProgram(MaterialPath + "EclairageFeuMaterial/EclairageFeu-VS.glsl", GL_VERTEX_SHADER);
    fp = new GLProgram(MaterialPath + "CactusMaterial/Cactus-fs.glsl", GL_FRAGMENT_SHADER);

    m_ProgramPipeline->useProgramStage(vp, GL_VERTEX_SHADER_BIT);
    m_ProgramPipeline->useProgramStage(fp, GL_FRAGMENT_SHADER_BIT);

    l_Model = glGetUniformLocation(vp->getId(), "Model");
    l_View = glGetUniformLocation(vp->getId(), "View");
    l_Proj = glGetUniformLocation(vp->getId(), "Proj");
    l_NormalMatrix = glGetUniformLocation(vp->getId(), "NormalMatrix");

    l_TexCouleur = glGetUniformLocation(fp->getId(), "tCouleur");
    l_TexNormales = glGetUniformLocation(fp->getId(), "tNormales");
    l_TexAlpha = glGetUniformLocation(fp->getId(), "tAlpha");
    l_TexTranslucidite = glGetUniformLocation(fp->getId(), "tTranslucidite");
    l_kD = glGetUniformLocation(fp->getId(), "kD");
    l_kS = glGetUniformLocation(fp->getId(), "kS");
    l_Brillance = glGetUniformLocation(fp->getId(), "brillance");
    l_kTranslucidite = glGetUniformLocation(fp->getId(), "kTranslucidite");

    m_Lumieres.localiser(fp->getId());
}

void CactusMaterial::render(Node *o) {
    envoyerTransformations(o);
    envoyerSurface();
    m_Lumieres.envoyer();

    m_ProgramPipeline->bind();
    o->drawGeometry(GL_TRIANGLES);
    m_ProgramPipeline->release();
}

void CactusMaterial::envoyerTransformations(Node *o) {
    glm::mat4 model = o->frame()->getModelMatrix();
    glm::mat3 normalMatrix = glm::inverseTranspose(glm::mat3(model));
    glm::mat4 view = scene->camera()->getViewMatrix();
    glm::mat4 proj = scene->camera()->getProjectionMatrix();

    glProgramUniformMatrix4fv(vp->getId(), l_Model, 1, GL_FALSE, glm::value_ptr(model));
    glProgramUniformMatrix3fv(vp->getId(), l_NormalMatrix, 1, GL_FALSE, glm::value_ptr(normalMatrix));
    glProgramUniformMatrix4fv(vp->getId(), l_View, 1, GL_FALSE, glm::value_ptr(view));
    glProgramUniformMatrix4fv(vp->getId(), l_Proj, 1, GL_FALSE, glm::value_ptr(proj));
}

void CactusMaterial::envoyerSurface() {
    glProgramUniformHandleui64ARB(fp->getId(), l_TexCouleur, m_TexCouleur.getHandle());
    glProgramUniformHandleui64ARB(fp->getId(), l_TexNormales, m_TexNormales.getHandle());
    glProgramUniformHandleui64ARB(fp->getId(), l_TexAlpha, m_TexAlpha.getHandle());
    glProgramUniformHandleui64ARB(fp->getId(), l_TexTranslucidite, m_TexTranslucidite.getHandle());
    glProgramUniform1f(fp->getId(), l_kD, kD);
    glProgramUniform1f(fp->getId(), l_kS, kS);
    glProgramUniform1f(fp->getId(), l_Brillance, brillance);
    glProgramUniform1f(fp->getId(), l_kTranslucidite, kTranslucidite);
}
