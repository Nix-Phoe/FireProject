
#include "FireMaterial.h"
#include "Node.h"
#include <glm/gtc/type_ptr.hpp>
#include "Scene.h"
#include <ctime>

FireMaterial::FireMaterial(std::string name, float decalage) : MaterialGL(name) {

    vp = new GLProgram(MaterialPath + "FireMaterial/Fire-VS.glsl", GL_VERTEX_SHADER);
    fp = new GLProgram(MaterialPath + "FireMaterial/Fire-FS.glsl", GL_FRAGMENT_SHADER);

    m_ProgramPipeline->useProgramStage(vp, GL_VERTEX_SHADER_BIT);
    m_ProgramPipeline->useProgramStage(fp, GL_FRAGMENT_SHADER_BIT);

    l_View = glGetUniformLocation(vp->getId(), "View");
    l_Proj = glGetUniformLocation(vp->getId(), "Proj");
    l_Model = glGetUniformLocation(vp->getId(), "Model");

    // "temps" est lu dans le fragment shader (bruit de la flamme qui defile)
    l_Temps = glGetUniformLocation(fp->getId(), "temps");
    temps = decalage;
}

FireMaterial::~FireMaterial() {}

void FireMaterial::render(Node *o) {

    // Melange additif : le fond noir du shader n'ajoute rien (transparent),
    // les zones claires s'ajoutent a la scene -> effet lumineux.
    glEnable(GL_BLEND);
    glBlendFunc(GL_ONE, GL_ONE);
    // La flamme ne doit pas masquer ce qui est derriere elle (pas d'ecriture
    // de profondeur) ; le test de profondeur reste actif pour qu'elle soit
    // cachee par les objets opaques devant elle.
    glDepthMask(GL_FALSE);

    m_ProgramPipeline->bind();
    o->drawGeometry(GL_TRIANGLES);
    m_ProgramPipeline->release();

    // Retour a l'etat par defaut pour les autres materiaux
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}

void FireMaterial::animate(Node *o, const float elapsedTime) {

   
   
    
   // Les matrices permettant de faire l'affichage
   glm::mat4 view = Scene::getInstance()->camera()->getViewMatrix();
   glm::mat4 proj = Scene::getInstance()->camera()->getProjectionMatrix();
   glm::mat4 model = o->frame()->getModelMatrix();

  

 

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

   // Temps de l'animation : elapsedTime est la duree de la frame en ms.
   // NB : si ce materiau est partage par plusieurs noeuds, animate() est appele
   // une fois par noeud et le temps avancerait plus vite -> un materiau par flamme.
   temps += elapsedTime * 0.001f;
   glProgramUniform1f(fp->getId(), l_Temps, temps);
}
