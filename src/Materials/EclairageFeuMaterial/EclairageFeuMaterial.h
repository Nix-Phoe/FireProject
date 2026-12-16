#ifndef _EclairageFeuMaterial_
#define _EclairageFeuMaterial_

#include "MaterialGL.h"
#include "Texture2D.h"
#include <glm/glm.hpp>

// Position et directions sont exprimees dans le repere du noeud "Scene".
struct LumieresScene {
    glm::vec3 positionFeu;
    glm::vec3 couleurFeu;
    float puissanceFeu;
    glm::vec3 couleurAmbiante;
    glm::vec3 directionEtoiles;
    glm::vec3 couleurEtoiles;
};

// Surface avec texture et normal map, eclairee par le feu et le ciel etoile.
// Tout est envoye dans render() : un materiau peut servir a plusieurs noeuds.
class EclairageFeuMaterial : public MaterialGL {
public:
    EclairageFeuMaterial(const std::string &name, const std::string &fichierCouleur, const std::string &fichierNormales);

    void render(Node *o) override;

    static LumieresScene lumieres;

    glm::vec3 teinte = glm::vec3(1.0f);
    float repetition = 1.0f;
    float speculaire = 0.1f;
    float rayonBraises = 0.0f; // autour de l'origine du modele, 0 = sans braises
    glm::vec3 couleurBraises = glm::vec3(0.0f);

private:
    void envoyerTransformations(Node *o);
    void envoyerSurface();
    void envoyerLumieres();

    Texture2D m_TexCouleur;
    Texture2D m_TexNormales;

    GLProgram *vp;
    GLProgram *fp;

    GLint l_Model, l_View, l_Proj, l_NormalMatrix;
    GLint l_TexCouleur, l_TexNormales, l_Teinte, l_Repetition, l_Speculaire, l_RayonBraises, l_CouleurBraises;
    GLint l_PosCam, l_PosFeu, l_CouleurFeu, l_IntensiteFeu, l_CouleurAmbiante, l_DirEtoiles, l_CouleurEtoiles;
};

#endif
