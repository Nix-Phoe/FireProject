#ifndef _CielMaterial_
#define _CielMaterial_

#include "MaterialGL.h"
#include "Texture2D.h"

class CielMaterial : public MaterialGL {
public:
    CielMaterial(std::string name = "");

    ~CielMaterial();

    virtual void render(Node *o);

    virtual void animate(Node *o, const float elapsedTime);

    virtual void displayInterface() {};

    void setTextures(Texture2D *couleur);
    void setExposure(float exposure);
    void setUseEquirectangular(bool enabled);

protected:
    GLProgram *vp;
    GLProgram *fp;

    GLint l_View, l_Proj, l_Model; // locations des matrices
    GLint l_exposure, l_equi;

    //Les adresses des textures 
    GLint l_Tex1;

    //Les textures (Pointeur)
    Texture2D *m_tex1 = nullptr;
    float m_exposure = 1.0f;
    bool m_useEquirectangular = true;
};

#endif