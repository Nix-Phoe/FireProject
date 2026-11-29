#include "TextureMaterial.h"
#include "Node.h"
#include "Scene.h"
#include <glm/gtc/type_ptr.hpp>

TextureMaterial::TextureMaterial(std::string name) : MaterialGL(name) {

    vp = new GLProgram(MaterialPath + "TextureMaterial/Texture-vs.glsl", GL_VERTEX_SHADER);
    fp = new GLProgram(MaterialPath + "TextureMaterial/Texture-fs.glsl", GL_FRAGMENT_SHADER);

    m_ProgramPipeline->useProgramStage(vp, GL_VERTEX_SHADER_BIT);
    m_ProgramPipeline->useProgramStage(fp, GL_FRAGMENT_SHADER_BIT);

    l_View = glGetUniformLocation(vp->getId(), "View");
    l_Proj = glGetUniformLocation(vp->getId(), "Proj");
    l_Model = glGetUniformLocation(vp->getId(), "Model");
    l_PosLum = glGetUniformLocation(vp->getId(), "posLum"); // fp, plus vp
    l_PosCam = glGetUniformLocation(vp->getId(), "posCam");
    l_kA = glGetUniformLocation(fp->getId(), "kA");
    l_kD = glGetUniformLocation(fp->getId(), "kD");
    l_kS = glGetUniformLocation(fp->getId(), "kS");
    l_s = glGetUniformLocation(fp->getId(), "s");
    l_CA = glGetUniformLocation(fp->getId(), "couleurAmbiante");
    l_CD = glGetUniformLocation(fp->getId(), "couleurDiffuse");
    l_CL = glGetUniformLocation(fp->getId(), "couleurLumiere");
    l_Tex1 = glGetUniformLocation(fp->getId(), "tex1");
    l_Tex2 = glGetUniformLocation(fp->getId(), "tex2");
    l_Tex3 = glGetUniformLocation(fp->getId(), "tex3");

    m_lumiere = Scene::getInstance()->getNode("lumiere");
  
}

TextureMaterial::~TextureMaterial() {}

void TextureMaterial::render(Node *o) {

    m_ProgramPipeline->bind();

    o->drawGeometry(GL_TRIANGLES);
    m_ProgramPipeline->release();
}

void TextureMaterial::animate(Node *o, const float elapsedTime) {

    // Matrices Model, View, Proj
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

    // Position de la lumiere : le point P (0, 5, 0), defini dans le repere de la scene
    glm::vec3 P = glm::vec3(0.0f, 0.0f, 0.0f);

    // Le shader travaille dans le repere de l'objet : on convertit P du repere
    // de la scene vers le repere de o. A refaire a chaque frame, car le repere
    // de o change quand on manipule l'objet.
    //Frame *repereScene = Scene::getInstance()->frame();
    //glm::vec3 Pobjet = repereScene->convertPtTo(P, o->frame());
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
    

}
void TextureMaterial::setTextures(Texture2D *couleur, Texture2D *melange , Texture2D *normales) {
    m_tex1 = couleur;
    m_tex2 = melange;
    m_tex3 = normales;

}