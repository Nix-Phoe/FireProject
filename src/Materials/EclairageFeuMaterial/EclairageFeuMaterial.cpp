#include "EclairageFeuMaterial.h"
#include "Node.h"
#include <glm/gtc/matrix_inverse.hpp>
#include <glm/gtc/type_ptr.hpp>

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

    m_Lumieres.localiser(fp->getId());
}

void EclairageFeuMaterial::render(Node *o) {
    envoyerTransformations(o);
    envoyerSurface();
    m_Lumieres.envoyer();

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
