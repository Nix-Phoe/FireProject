#ifndef _PhongMaterial_
#define _PhongMaterial_

#include "MaterialGL.h"

class PhongMaterial : public MaterialGL {
public:
    PhongMaterial(std::string name = "");

    ~PhongMaterial();

    virtual void render(Node *o);

    virtual void animate(Node *o, const float elapsedTime);

    virtual void displayInterface() {};

protected:
    GLProgram *vp;
    GLProgram *fp;

    GLint l_View, l_Proj, l_Model; // locations des matrices
    GLint l_PosLum;                // location de la position de la lumiere
    GLint l_PosCam;
    GLint l_kA, l_kD, l_kS, l_s; //AjOUT : COEFFICIENTS 
    GLint l_CA, l_CD, l_CL;//Ajout: Couleur

    Node *m_lumiere;
    
};

#endif