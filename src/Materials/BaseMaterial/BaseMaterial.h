

#ifndef _BaseMaterial_
#define _BaseMaterial_

#include "MaterialGL.h"
#include <ctime>

class BaseMaterial : public MaterialGL {
public:
    BaseMaterial(std::string name = "");

    ~BaseMaterial();

    virtual void render(Node *o);

    virtual void animate(Node *o, const float elapsedTime);

    virtual void displayInterface(){};

protected:
    GLProgram *vp;
    GLProgram *fp;
    GLuint l_View, l_Proj, l_Model; // location of uniforms
    //GLuint l_temps, l_amplitude; //Les accumulateurs
    //GLuint vitesse;
    //std::chrono::steady_clock::time_point le_debut;

   // float temps_accumulé;
   // float amplitude_accumulé;
   // float la_vitesse;
    
};

#endif