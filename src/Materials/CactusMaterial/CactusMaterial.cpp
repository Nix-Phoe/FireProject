#include "CactusMaterial.h"
#include "Node.h"
#include "Scene.h"
#include <glm/gtc/type_ptr.hpp>

CactusMaterial::CactusMaterial(std::string name) : MaterialGL(name) {

    vp = new GLProgram(MaterialPath + "CactusMaterial/Cactus-vs.glsl", GL_VERTEX_SHADER);
    fp = new GLProgram(MaterialPath + "CactusMaterial/Cactus-fs.glsl", GL_FRAGMENT_SHADER);

    m_ProgramPipeline->useProgramStage(vp, GL_VERTEX_SHADER_BIT);
    m_ProgramPipeline->useProgramStage(fp, GL_FRAGMENT_SHADER_BIT);

    l_View = glGetUniformLocation(vp->getId(), "View");
    l_Proj = glGetUniformLocation(vp->getId(), "Proj");
    l_Model = glGetUniformLocation(vp->getId(), "Model");
    l_PosLum = glGetUniformLocation(vp->getId(), "posLum");
    l_PosCam = glGetUniformLocation(vp->getId(), "posCam");

    l_kA = glGetUniformLocation(fp->getId(), "kA");
    l_kD = glGetUniformLocation(fp->getId(), "kD");
    l_kS = glGetUniformLocation(fp->getId(), "kS");
    l_s = glGetUniformLocation(fp->getId(), "s");
    l_CA = glGetUniformLocation(fp->getId(), "couleurAmbiante");
    l_CD = glGetUniformLocation(fp->getId(), "couleurDiffuse");
    l_CL = glGetUniformLocation(fp->getId(), "couleurLumiere");
    l_t = glGetUniformLocation(fp->getId(), "kTranslucency");

    l_Tex1 = glGetUniformLocation(fp->getId(), "tDiffus");
    l_Tex2 = glGetUniformLocation(fp->getId(), "tNormale");
    l_Tex3 = glGetUniformLocation(fp->getId(), "tAlpha");
    l_Tex4 = glGetUniformLocation(fp->getId(), "tTranslucency");

    m_lumiere = Scene::getInstance()->getNode("lumiere");
}

CactusMaterial::~CactusMaterial() {}

void CactusMaterial::render(Node *o) {

    m_ProgramPipeline->bind();

    o->drawGeometry(GL_TRIANGLES);
    m_ProgramPipeline->release();
}

void CactusMaterial::animate(Node *o, const float elapsedTime) {

    glm::mat4 model = o->frame()->getModelMatrix();
    glm::mat4 view = Scene::getInstance()->camera()->getViewMatrix();
    glm::mat4 proj = Scene::getInstance()->camera()->getProjectionMatrix();

    glProgramUniformMatrix4fv(vp->getId(), l_Model, 1, GL_FALSE, glm::value_ptr(model));
    glProgramUniformMatrix4fv(vp->getId(), l_View, 1, GL_FALSE, glm::value_ptr(view));
    glProgramUniformMatrix4fv(vp->getId(), l_Proj, 1, GL_FALSE, glm::value_ptr(proj));
    glProgramUniform1f(fp->getId(), l_kA, 0.4f);
    glProgramUniform1f(fp->getId(), l_kD, 0.8f);
    glProgramUniform1f(fp->getId(), l_kS, 0.8f);
    glProgramUniform1f(fp->getId(), l_s, 32.0f);
    glProgramUniform3f(fp->getId(), l_CA, 0.6f, 0.6f, 0.6f);
    glProgramUniform3f(fp->getId(), l_CD, 0.6f, 0.6f, 0.6f);
    glProgramUniform3f(fp->getId(), l_CL, 1.0f, 1.0f, 1.0f);
    glProgramUniform1f(fp->getId(), l_t, 0.5f);

    glm::vec3 P = glm::vec3(0.0f, 0.0f, 0.0f);
   
    glm::vec3 Pobjet = m_lumiere->frame()->convertPtTo(P, o->frame());  
    glm::vec3 posCam = Scene::getInstance()->camera()->frame()->convertPtTo(P, o->frame());

    glProgramUniform3fv(vp->getId(), l_PosLum, 1, glm::value_ptr(Pobjet));
    glProgramUniform3fv(vp->getId(), l_PosCam, 1, glm::value_ptr(posCam));

    if (m_tex1) {
        glProgramUniformHandleui64ARB(fp->getId(), l_Tex1, m_tex1->getHandle());  
    } 
    if (m_tex2) {
        glProgramUniformHandleui64ARB(fp->getId(), l_Tex2, m_tex2->getHandle()); 
    }
    if (m_tex3) {
        glProgramUniformHandleui64ARB(fp->getId(), l_Tex3, m_tex3->getHandle());
    }
    if (m_tex4) {
        glProgramUniformHandleui64ARB(fp->getId(), l_Tex4, m_tex4->getHandle());
    }
}

void CactusMaterial::setTextures(Texture2D *diffuse, Texture2D *normales, Texture2D *alpha, Texture2D *translucency) {
    m_tex1 = diffuse;
    m_tex2 = normales;
    m_tex3 = alpha;
    m_tex4 = translucency;
}