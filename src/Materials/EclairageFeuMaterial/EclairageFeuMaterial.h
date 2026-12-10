#ifndef _EclairageFeuMaterial_
#define _EclairageFeuMaterial_

#include "MaterialGL.h"
#include "Texture2D.h"
#include <glm/glm.hpp>

// ---------------------------------------------------------------------------
// Materiau opaque eclaire par le feu de camp :
//  - une lumiere ponctuelle orange placee au centre du feu, dont l'intensite
//    vacille au cours du temps (somme de sinus) ;
//  - une faible lumiere ambiante bleutee (nuit) ;
//  - une couleur d'emission optionnelle (braises qui brillent seules).
//
// Toutes les uniforms dependant du noeud (Model, NormalMatrix) sont envoyees
// dans render() et non dans animate() : un meme materiau peut donc etre
// partage par plusieurs noeuds (toutes les pierres, toutes les buches...).
// ---------------------------------------------------------------------------
class EclairageFeuMaterial : public MaterialGL {
public:
    // couleur  : couleur diffuse de l'objet
    // emission : couleur ajoutee sans eclairage (0 = aucun rayonnement propre)
    // speculaire : force du reflet (0 = mat)
    EclairageFeuMaterial(std::string name, glm::vec3 couleur,
                         glm::vec3 emission = glm::vec3(0.0f), float speculaire = 0.1f);

    ~EclairageFeuMaterial();

    virtual void render(Node *o);

    virtual void animate(Node *o, const float elapsedTime);

    virtual void displayInterface(){};

    // Texture de couleur + normal map (OpenGL), repetees "repetition" fois sur le modele
    void setTextures(Texture2D *couleur, Texture2D *normales, float repetition = 1.0f);

    float rayonBraises = 0.0f; // rayon (repere du modele) des charbons autour de son origine

    // Parametres de la lumiere du feu, communs a tous les materiaux de ce type
    static glm::vec3 positionFeu;   // dans le repere du noeud "Scene"
    static glm::vec3 couleurFeu;
    static float puissanceFeu;
    static glm::vec3 couleurAmbiante;
    static glm::vec3 directionCiel; // vers la lumiere des etoiles, repere "Scene"
    static glm::vec3 couleurCiel;

protected:
    GLProgram *vp;
    GLProgram *fp;

    // Vertex shader
    GLint l_View, l_Proj, l_Model, l_NormalMatrix;
    // Fragment shader
    GLint l_Couleur, l_Emission, l_Speculaire;
    GLint l_PosFeu, l_CouleurFeu, l_IntensiteFeu, l_PosCam, l_Ambiante;
    GLint l_TexCouleur, l_TexNormales, l_AvecTextures, l_Repetition;
    GLint l_DirCiel, l_CouleurCiel, l_RayonBraises;

    Texture2D *m_TexCouleur = nullptr;
    Texture2D *m_TexNormales = nullptr;
    float m_Repetition = 1.0f;

    glm::vec3 m_Couleur;
    glm::vec3 m_Emission;
    float m_Speculaire;
};

#endif
