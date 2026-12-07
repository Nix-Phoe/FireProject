#include "CielMaterial.h"
#include "Node.h"
#include "Scene.h"
#include <glm/gtc/type_ptr.hpp>

CielMaterial::CielMaterial(std::string name) : MaterialGL(name) {

    vp = new GLProgram(MaterialPath + "CielMaterial/Texture-vs.glsl", GL_VERTEX_SHADER);
    fp = new GLProgram(MaterialPath + "CielMaterial/Texture-fs.glsl", GL_FRAGMENT_SHADER);

    m_ProgramPipeline->useProgramStage(vp, GL_VERTEX_SHADER_BIT);
    m_ProgramPipeline->useProgramStage(fp, GL_FRAGMENT_SHADER_BIT);

    l_View = glGetUniformLocation(vp->getId(), "View");
    l_Proj = glGetUniformLocation(vp->getId(), "Proj");
    l_Model = glGetUniformLocation(vp->getId(), "Model");

    l_Tex1 = glGetUniformLocation(fp->getId(), "skyTexture");
    l_exposure = glGetUniformLocation(fp->getId(), "uExposure");
    l_equi = glGetUniformLocation(fp->getId(), "uUseEquirectangular");
  
    if (l_exposure != -1) {
        glProgramUniform1f(fp->getId(), l_exposure, m_exposure);
    }
    if (l_equi != -1) {
        glProgramUniform1i(fp->getId(), l_equi, m_useEquirectangular ? 1 : 0);
    }
}

CielMaterial::~CielMaterial() {}

void CielMaterial::render(Node *o) {

    // Sauvegarde de l'état OpenGL pour éviter d'impacter le reste de la scène
    GLboolean cullWasEnabled = glIsEnabled(GL_CULL_FACE);
    GLint prevDepthFunc = GL_LESS;
    glGetIntegerv(GL_DEPTH_FUNC, &prevDepthFunc);

    glDisable(GL_CULL_FACE);
    glDepthFunc(GL_LEQUAL);

    m_ProgramPipeline->bind();

    o->drawGeometry(GL_TRIANGLES);
    m_ProgramPipeline->release();

    glDepthFunc(prevDepthFunc);
    if (cullWasEnabled) {
        glEnable(GL_CULL_FACE);
    }
}

void CielMaterial::animate(Node *o, const float elapsedTime) {

    // Matrices Model, View, Proj
    glm::mat4 model = o->frame()->getModelMatrix();
    glm::mat4 view = Scene::getInstance()->camera()->getViewMatrix();
    glm::mat4 proj = Scene::getInstance()->camera()->getProjectionMatrix();

    glm::mat4 viewNoTranslation = glm::mat4(glm::mat3(view));

    if (l_Model != -1) {
        glProgramUniformMatrix4fv(vp->getId(), l_Model, 1, GL_FALSE, glm::value_ptr(model));
    }
    if (l_View != -1) {
        glProgramUniformMatrix4fv(vp->getId(), l_View, 1, GL_FALSE, glm::value_ptr(viewNoTranslation));
    }
    if (l_Proj != -1) {
        glProgramUniformMatrix4fv(vp->getId(), l_Proj, 1, GL_FALSE, glm::value_ptr(proj));
    }

    if (m_tex1 && l_Tex1 != -1) {
        glProgramUniformHandleui64ARB(fp->getId(), l_Tex1, m_tex1->getHandle());
    }

    if (l_exposure != -1) {
        glProgramUniform1f(fp->getId(), l_exposure, m_exposure);
    }
    if (l_equi != -1) {
        glProgramUniform1i(fp->getId(), l_equi, m_useEquirectangular ? 1 : 0);
    }
}

void CielMaterial::setTextures(Texture2D *couleur) {
    m_tex1 = couleur;
}

void CielMaterial::setExposure(float exposure) {
    m_exposure = exposure;
}

void CielMaterial::setUseEquirectangular(bool enabled) {
    m_useEquirectangular = enabled;
}