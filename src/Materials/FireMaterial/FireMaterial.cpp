#include "FireMaterial.h"
#include "Node.h"
#include <glm/gtc/type_ptr.hpp>

FireMaterial::FireMaterial(const std::string &name, float decalage) : MaterialGL(name), m_Temps(decalage) {

    vp = new GLProgram(MaterialPath + "FireMaterial/Fire-VS.glsl", GL_VERTEX_SHADER);
    fp = new GLProgram(MaterialPath + "FireMaterial/Fire-FS.glsl", GL_FRAGMENT_SHADER);

    m_ProgramPipeline->useProgramStage(vp, GL_VERTEX_SHADER_BIT);
    m_ProgramPipeline->useProgramStage(fp, GL_FRAGMENT_SHADER_BIT);

    l_Model = glGetUniformLocation(vp->getId(), "Model");
    l_View = glGetUniformLocation(vp->getId(), "View");
    l_Proj = glGetUniformLocation(vp->getId(), "Proj");
    l_Temps = glGetUniformLocation(fp->getId(), "temps");
}

void FireMaterial::render(Node *o) {
    glm::mat4 model = o->frame()->getModelMatrix();
    glm::mat4 view = scene->camera()->getViewMatrix();
    glm::mat4 proj = scene->camera()->getProjectionMatrix();

    glProgramUniformMatrix4fv(vp->getId(), l_Model, 1, GL_FALSE, glm::value_ptr(model));
    glProgramUniformMatrix4fv(vp->getId(), l_View, 1, GL_FALSE, glm::value_ptr(view));
    glProgramUniformMatrix4fv(vp->getId(), l_Proj, 1, GL_FALSE, glm::value_ptr(proj));
    glProgramUniform1f(fp->getId(), l_Temps, m_Temps);

    // Melange additif sans ecriture de profondeur : les flammes s'ajoutent a la scene
    glEnable(GL_BLEND);
    glBlendFunc(GL_ONE, GL_ONE);
    glDepthMask(GL_FALSE);

    m_ProgramPipeline->bind();
    o->drawGeometry(GL_TRIANGLES);
    m_ProgramPipeline->release();

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}

void FireMaterial::animate(Node *o, const float elapsedTime) {
    m_Temps += elapsedTime * 0.001f; // elapsedTime en millisecondes
}
