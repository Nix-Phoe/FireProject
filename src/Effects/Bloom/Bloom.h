#pragma once
#include "EffectGL.h"
#include "Effects/Flou/Flou.h"

class Bloom : public EffectGL {
public:
    Bloom(std::string name, int width, int height);
    ~Bloom();
    virtual void apply(FrameBufferObject *src, FrameBufferObject *target);
    virtual void animate(const float elapsedTime);
    virtual void displayInterface();

protected:
    GLProgram *vp;
    GLProgram *fpSeuil;
    GLProgram *fpCombine;

    GLuint l_TextureSeuil, l_Seuil;
    GLuint l_TextureSrcCombine, l_TextureBloomCombine, l_Intensite;

    FrameBufferObject *FBO1; // zones lumineuses
    FrameBufferObject *FBO2; // zones lumineuses floutées

    Flou *flou; // l'effet de flou de l'étape précédente, réutilisé tel quel

    float seuil = 0.75f;
    float intensite = 1.0f;
};