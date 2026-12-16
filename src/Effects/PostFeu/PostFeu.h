#pragma once

#include "EffectGL.h"
#include <glm/glm.hpp>

// Post-traitement du feu de camp, en trois etapes :
//  1. etincelles et cendres dessinees sur l'image, cachees par le decor grace a la profondeur ;
//  2. lueur autour des zones chaudes (extraction puis flou au quart de la resolution) ;
//  3. etalonnage chaud des couleurs et vignettage.
class PostFeu : public EffectGL {
public:
    PostFeu(const std::string &name, int largeur, int hauteur);

    void apply(FrameBufferObject *src, FrameBufferObject *target) override;

    void animate(const float elapsedTime) override;

    void redimensionner(int largeur, int hauteur);

    float intensiteLueur = 1.3f;
    float seuilLueur = 0.65f;

private:
    void envoyerParticules(int largeur, int hauteur);
    void flouter(FrameBufferObject *src, FrameBufferObject *cible, glm::vec2 direction);
    void passe(GLProgram *fp, FrameBufferObject *cible);

    float m_Temps = 0.0f; // secondes

    FrameBufferObject *m_Scene;  // scene + particules, pleine resolution
    FrameBufferObject *m_LueurA; // quart de resolution
    FrameBufferObject *m_LueurB;

    GLProgram *vp;
    GLProgram *fpParticules, *fpLueur, *fpFlou, *fpFinal;

    GLint l_PScene, l_PProfondeur, l_NbEtincelles, l_Etincelles, l_CouleursEtincelles, l_NbCendres, l_Cendres, l_CouleursCendres;
    GLint l_LScene, l_LSeuil;
    GLint l_FTexture, l_FDirection;
    GLint l_FinScene, l_FinLueur, l_FinIntensite;
};
