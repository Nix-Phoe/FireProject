
#include "BaseMaterial.h"
#include "Node.h"
#include <glm/gtc/type_ptr.hpp>
#include "Scene.h"
#include <ctime>

BaseMaterial::BaseMaterial(std::string name) : MaterialGL(name) {

    vp = new GLProgram(MaterialPath + "BaseMaterial/Main-VS.glsl", GL_VERTEX_SHADER);
    fp = new GLProgram(MaterialPath + "BaseMaterial/Main-FS.glsl", GL_FRAGMENT_SHADER);

    m_ProgramPipeline->useProgramStage(vp, GL_VERTEX_SHADER_BIT);
    m_ProgramPipeline->useProgramStage(fp, GL_FRAGMENT_SHADER_BIT);

    l_View = glGetUniformLocation(vp->getId(), "View");
    l_Proj = glGetUniformLocation(vp->getId(), "Proj");
    l_Model = glGetUniformLocation(vp->getId(), "Model");

    //Le temps pour déformation:
    //le_debut = std::chrono::steady_clock::now();

    //temps_accumulé = 0.0f;
    //amplitude_accumulé = 0.01f;
   // la_vitesse = 0.01f;

    //l_temps = glGetUniformLocation(vp->getId(), "temps");
    //l_amplitude = glGetUniformLocation(vp->getId(), "amplitude");
    //vitesse = glGetUniformLocation(vp->getId(), "vitesse");
   
}

BaseMaterial::~BaseMaterial() {}

void BaseMaterial::render(Node *o) {

    m_ProgramPipeline->bind();

    o->drawGeometry(GL_TRIANGLES);
    m_ProgramPipeline->release();
}

void BaseMaterial::animate(Node *o, const float elapsedTime) {

    /**********************************************
    TP 2 - A completer
    Calculer et Transmettre les matrices Model View et Proj au shaders
    - Utilisez glm::value_ptr(mat) pour trouver le pointeur de la matrice mat a transmettre au GPU via la fonction glProgramUniform*()
    - Une matrice 4X4 se transmet grace a glProgramUniformMatrix4fv
    ***********************************************/
   
    
   // Les matrices permettant de faire l'affichage
   glm::mat4 view = Scene::getInstance()->camera()->getViewMatrix();
   glm::mat4 proj = Scene::getInstance()->camera()->getProjectionMatrix();
   glm::mat4 model = o->frame()->getModelMatrix();

  

  /*
    std::chrono::duration<float> ecoule = std::chrono::steady_clock::now() - le_debut;
    float temps = ecoule.count() ;
    temps_accumulé = temps ;
  */ 
   
   /*glProgramUniform1f(
       vp->getId(),
       vitesse,
       la_vitesse);*/ 

  /*
    glProgramUniform1f(
       vp->getId(),
       l_amplitude,
       amplitude_accumulé);
  */ 

   /*
    glProgramUniform1f(
       vp->getId(),
       l_temps,
       temps_accumulé);
   */

   glProgramUniformMatrix4fv(
       vp->getId(),
       l_View,
       1,
       GL_FALSE,
       glm::value_ptr(view)
   );

   glProgramUniformMatrix4fv(
       vp->getId(),
       l_Proj,
       1,
       GL_FALSE,
       glm::value_ptr(proj)
   );

   glProgramUniformMatrix4fv(
       vp->getId(),
       l_Model,
       1,
       GL_FALSE,
       glm::value_ptr(model)
   );
   
   
}
