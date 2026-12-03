

#ifndef _FireMaterial_
#define _FireMaterial_

#include "MaterialGL.h"
#include <ctime>

class FireMaterial : public MaterialGL {
public:
    // decalage : temps de depart (s) -> chaque flamme a une forme differente.
    // Un FireMaterial par noeud : Model est envoye dans animate().
    FireMaterial(std::string name = "", float decalage = 0.0f);

    ~FireMaterial();

    virtual void render(Node *o);

    virtual void animate(Node *o, const float elapsedTime);

    virtual void displayInterface(){};

protected:
    GLProgram *vp;
    GLProgram *fp;
    GLuint l_View, l_Proj, l_Model; // location of uniforms (vertex shader)
    GLuint l_Temps;                 // location de "temps" (fragment shader)
    float temps;                    // temps accumule en secondes (remplace iTime)

};

#endif