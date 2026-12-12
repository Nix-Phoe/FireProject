#ifndef _CactusMaterial_
#define _CactusMaterial_

#include "MaterialGL.h"
#include "Texture2D.h"

class CactusMaterial : public MaterialGL {
public:
    CactusMaterial(std::string name = "");

    ~CactusMaterial();

    virtual void render(Node *o);

    virtual void animate(Node *o, const float elapsedTime);

    virtual void displayInterface() {};

    void setTextures(Texture2D *diffus, Texture2D *normales = nullptr, Texture2D *alpha = nullptr, Texture2D *translucency = nullptr);

protected:
    GLProgram *vp;
    GLProgram *fp;

    GLint l_View, l_Proj, l_Model;
    GLint l_PosLum;                
    GLint l_PosCam;
    GLint l_kA, l_kD, l_kS, l_s, l_t; //COEFFICIENTS 
    GLint l_CA, l_CD, l_CL;//Couleur

    //Les adresses des textures 
    GLint l_Tex1, l_Tex2, l_Tex3, l_Tex4;

    //Les textures (Pointeur)
    Texture2D *m_tex1 = nullptr;
    Texture2D *m_tex2 = nullptr;
    Texture2D *m_tex3 = nullptr;
    Texture2D *m_tex4 = nullptr;

    Node *m_lumiere;
};

#endif