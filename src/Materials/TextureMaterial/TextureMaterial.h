#ifndef _TextureMaterial_
#define _TextureMaterial_

#include "MaterialGL.h"
#include "Texture2D.h"

class TextureMaterial : public MaterialGL {
public:
    TextureMaterial(std::string name = "");

    ~TextureMaterial();

    virtual void render(Node *o);

    virtual void animate(Node *o, const float elapsedTime);

    virtual void displayInterface() {};

    void setTextures(Texture2D *couleur, Texture2D *melange = nullptr, Texture2D *normales = nullptr);

protected:
    GLProgram *vp;
    GLProgram *fp;

    GLint l_View, l_Proj, l_Model; // locations des matrices
    GLint l_PosLum;                // location de la position de la lumiere
    GLint l_PosCam;
    GLint l_kA, l_kD, l_kS, l_s; //AjOUT : COEFFICIENTS 
    GLint l_CA, l_CD, l_CL;//Ajout: Couleur

    //Les adresses des textures 
    GLint l_Tex1, l_Tex2, l_Tex3;

    //Les textures (Pointeur)
    Texture2D *m_tex1 = nullptr;
    Texture2D *m_tex2 = nullptr;
    Texture2D *m_tex3 = nullptr;

    Node *m_lumiere;
    
};

#endif