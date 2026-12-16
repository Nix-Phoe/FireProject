#ifndef _CactusMaterial_
#define _CactusMaterial_

#include "Lumieres.h"
#include "MaterialGL.h"
#include "Texture2D.h"

// Feuillage decoupe par un masque alpha, eclaire par le feu et les etoiles (Phong).
// La translucidite laisse passer la lumiere du feu a travers les feuilles.
// Tout est envoye dans render() : un materiau peut servir a plusieurs noeuds.
class CactusMaterial : public MaterialGL {
public:
    CactusMaterial(const std::string &name, const std::string &fichierCouleur, const std::string &fichierNormales,
                   const std::string &fichierAlpha, const std::string &fichierTranslucidite);

    void render(Node *o) override;

    float kD = 0.8f;
    float kS = 0.3f;
    float brillance = 32.0f;
    float kTranslucidite = 0.5f;

private:
    void envoyerTransformations(Node *o);
    void envoyerSurface();

    Texture2D m_TexCouleur;
    Texture2D m_TexNormales;
    Texture2D m_TexAlpha;
    Texture2D m_TexTranslucidite;

    GLProgram *vp;
    GLProgram *fp;

    GLint l_Model, l_View, l_Proj, l_NormalMatrix;
    GLint l_TexCouleur, l_TexNormales, l_TexAlpha, l_TexTranslucidite;
    GLint l_kD, l_kS, l_Brillance, l_kTranslucidite;
    UniformsLumieres m_Lumieres;
};

#endif
