#include "FeuDeCamp.h"

#include "Materials/CactusMaterial/CactusMaterial.h"
#include "Materials/CielMaterial/CielMaterial.h"
#include "Materials/EclairageFeuMaterial/EclairageFeuMaterial.h"
#include "Materials/FireMaterial/FireMaterial.h"
#include "Scene.h"
#include <glm/gtc/constants.hpp>

namespace {

// Les cactus sont eclaires depuis le noeud "lumiere"
const glm::vec3 CENTRE_LUMIERE(0.0f, 0.8f, 0.0f);

const glm::vec3 AXE_X(1.0f, 0.0f, 0.0f);
const glm::vec3 AXE_Y(0.0f, 1.0f, 0.0f);
const glm::vec3 AXE_Z(0.0f, 0.0f, 1.0f);

ModelGL *chargerModele(Scene *scene, const std::string &fichier) {
    return scene->m_Models.get<ModelGL>(ObjPath + fichier);
}

Node *ajouterNoeud(Scene *scene, const std::string &nom, ModelGL *modele, MaterialGL *materiau) {
    Node *noeud = scene->getNode(nom);
    noeud->setModel(modele);
    noeud->setMaterial(materiau);
    scene->getSceneNode()->adopt(noeud);
    return noeud;
}

void reglerLumieres() {
    LumieresScene &lumieres = EclairageFeuMaterial::lumieres;
    lumieres.positionFeu = glm::vec3(0.0f, 0.45f, 0.0f);
    lumieres.couleurFeu = glm::vec3(1.0f, 0.55f, 0.2f);
    lumieres.puissanceFeu = 3.6f;
    lumieres.couleurAmbiante = glm::vec3(0.05f, 0.06f, 0.10f);
    lumieres.directionEtoiles = glm::vec3(-0.4f, 1.0f, 0.3f);
    lumieres.couleurEtoiles = glm::vec3(0.22f, 0.28f, 0.45f);
}

void creerCiel(Scene *scene) {
    CielMaterial *materiau = new CielMaterial("ciel");
    materiau->setTextures(new Texture2D(ObjPath + "Textures/ciel.jpg"));
    materiau->setExposure(0.5f);

    Node *ciel = ajouterNoeud(scene, "ciel", chargerModele(scene, "Sphere.obj"), materiau);
    ciel->frame()->scale(glm::vec3(10000.0f));
}

void creerSol(Scene *scene) {
    EclairageFeuMaterial *terre = new EclairageFeuMaterial("terre",
                                                           ObjPath + "Textures/Ground090_4K-PNG_Color.png",
                                                           ObjPath + "Textures/Ground090_4K-PNG_NormalGL.png");
    terre->repetition = 6.0f;
    terre->speculaire = 0.02f;
    terre->rayonBraises = 0.12f;
    terre->couleurBraises = glm::vec3(0.55f, 0.14f, 0.02f);

    Node *sol = ajouterNoeud(scene, "Sol", chargerModele(scene, "Wall.obj"), terre);
    sol->frame()->translate(glm::vec3(0.0f, -0.2f, 0.0f)); // dessus de la dalle a y = 0
    sol->frame()->scale(glm::vec3(10.5f, 10.0f, 10.5f));
}

struct ModeleBranche {
    const char *fichier;
    glm::vec3 centre; // centre de la boite englobante
    float longueur;   // selon l'axe z du modele
};

struct Buche {
    int modele;
    float azimut, distance, hauteur, inclinaison; // angles en degres
    float longueur, epaisseur, roulis;
};

void creerBuches(Scene *scene) {
    const ModeleBranche modeles[] = {
        {"branche1.obj", glm::vec3(0.044f, 0.004f, -0.040f), 1.30f},
        {"branche2.obj", glm::vec3(0.033f, 0.069f, 0.002f), 1.04f},
        {"branche3.obj", glm::vec3(-0.023f, 0.037f, -0.077f), 0.78f},
    };
    const Buche buches[] = {
        // faisceau releve vers le centre
        {1, 15.0f, 0.46f, 0.20f, 24.0f, 1.00f, 2.5f, 20.0f},
        {1, 70.0f, 0.47f, 0.21f, 26.0f, 0.95f, 2.6f, 80.0f},
        {2, 128.0f, 0.45f, 0.19f, 23.0f, 0.95f, 2.4f, 200.0f},
        {0, 190.0f, 0.46f, 0.22f, 28.0f, 1.00f, 1.9f, 130.0f},
        {1, 250.0f, 0.47f, 0.20f, 25.0f, 0.95f, 2.5f, 300.0f},
        {2, 312.0f, 0.45f, 0.21f, 27.0f, 0.95f, 2.3f, 45.0f},
        // petit bois presque a plat
        {2, 100.0f, 0.40f, 0.06f, 6.0f, 0.65f, 1.6f, 10.0f},
        {1, 160.0f, 0.40f, 0.06f, 5.0f, 0.70f, 1.5f, 170.0f},
        {0, 280.0f, 0.36f, 0.07f, 7.0f, 0.70f, 1.2f, 250.0f},
    };

    EclairageFeuMaterial *bois = new EclairageFeuMaterial("bois",
                                                          ObjPath + "Textures/branches_couleur_2k.jpg",
                                                          ObjPath + "Textures/branches_normales_2k.png");
    bois->teinte = glm::vec3(1.7f, 1.4f, 1.2f);
    bois->speculaire = 0.05f;

    int numero = 0;
    for (const Buche &b : buches) {
        const ModeleBranche &m = modeles[b.modele];
        float azimut = glm::radians(b.azimut);

        Node *buche = ajouterNoeud(scene, "Buche" + std::to_string(numero++), chargerModele(scene, m.fichier), bois);
        Frame *repere = buche->frame();
        repere->translate(glm::vec3(b.distance * std::sin(azimut), b.hauteur, b.distance * std::cos(azimut)));
        repere->rotate(AXE_Y, azimut + glm::pi<float>()); // axe z du modele vers le centre
        repere->rotate(AXE_X, -glm::radians(b.inclinaison));
        repere->rotate(AXE_Z, glm::radians(b.roulis));
        repere->scale(glm::vec3(b.epaisseur, b.epaisseur, b.longueur / m.longueur));
        repere->translate(-m.centre);
    }
}

void creerCactus(Scene *scene) {
    Node *lumiere = scene->getNode("lumiere");
    lumiere->frame()->translate(CENTRE_LUMIERE);
    scene->getSceneNode()->adopt(lumiere);

    Texture2D *diffus = new Texture2D(ObjPath + "Textures/cactus-couleur.jpg");
    Texture2D *normales = new Texture2D(ObjPath + "Textures/cactus-normals.png");
    Texture2D *alpha = new Texture2D(ObjPath + "Textures/cactus-alpha.png");
    Texture2D *translucidite = new Texture2D(ObjPath + "Textures/cactus-translucency.png");

    const int nbModeles = 9;
    const int copiesParModele = 2;
    const float rayonBase = 2.5f;

    int instance = 0;
    for (int modele = 1; modele <= nbModeles; ++modele) {
        ModelGL *forme = chargerModele(scene, "cactus" + std::to_string(modele) + ".obj");

        for (int copie = 0; copie < copiesParModele; ++copie, ++instance) {
            float angle = glm::two_pi<float>() * instance / (nbModeles * copiesParModele);
            float rayon = rayonBase + (copie == 0 ? -0.4f : 0.6f) + 0.15f * ((modele % 3) - 1);
            std::string nom = "cactus" + std::to_string(modele) + "_inst" + std::to_string(copie);

            // Un materiau par cactus : CactusMaterial envoie ses uniforms dans animate()
            CactusMaterial *materiau = new CactusMaterial("MatCactus-" + nom);
            materiau->setTextures(diffus, normales, alpha, translucidite);

            Node *cactus = ajouterNoeud(scene, nom, forme, materiau);
            cactus->frame()->translate(CENTRE_LUMIERE + glm::vec3(rayon * std::cos(angle), -CENTRE_LUMIERE.y, rayon * std::sin(angle)));
            cactus->frame()->rotate(AXE_Y, -angle);
        }
    }
}

struct Flamme {
    glm::vec3 position;
    float largeur, hauteur, decalage;
};

// A appeler apres les objets opaques : les flammes sont melangees par-dessus.
void creerFlammes(Scene *scene) {
    const Flamme flammes[] = {
        {glm::vec3(0.00f, 0.0f, 0.00f), 0.80f, 1.40f, 0.0f},
        {glm::vec3(0.24f, 0.0f, 0.10f), 0.46f, 1.10f, 3.7f},
        {glm::vec3(-0.25f, 0.0f, -0.06f), 0.44f, 1.15f, 8.1f},
        {glm::vec3(0.04f, 0.0f, -0.24f), 0.40f, 0.95f, 12.9f},
        {glm::vec3(-0.13f, 0.0f, 0.23f), 0.40f, 0.80f, 17.3f},
        {glm::vec3(0.30f, 0.0f, -0.14f), 0.32f, 0.75f, 21.5f},
        {glm::vec3(-0.04f, 0.10f, 0.02f), 0.52f, 1.05f, 26.2f},
    };
    ModelGL *quad = chargerModele(scene, "Quad.obj");

    int numero = 0;
    for (const Flamme &f : flammes) {
        // La base visible de la flamme est a 1/8 du bas du quad
        glm::vec3 centre = f.position + glm::vec3(0.0f, 0.05f + 0.75f * f.hauteur, 0.0f);

        // Deux quads croises par flamme
        for (int k = 0; k < 2; k++, numero++) {
            FireMaterial *feu = new FireMaterial("feu" + std::to_string(numero), f.decalage + 1.3f * k);

            Node *flamme = ajouterNoeud(scene, "Flamme" + std::to_string(numero), quad, feu);
            flamme->frame()->translate(centre);
            flamme->frame()->rotate(AXE_Y, glm::quarter_pi<float>() + k * glm::half_pi<float>());
            flamme->frame()->scale(glm::vec3(f.largeur, f.hauteur, 1.0f));
        }
    }
}

} // namespace

void construireFeuDeCamp(Scene *scene) {
    reglerLumieres();
    creerCiel(scene);
    creerSol(scene);
    creerBuches(scene);
    creerCactus(scene);
    creerFlammes(scene);

    scene->camera()->lookAt(glm::vec3(0.0f, 0.55f, 0.0f),  // point vise
                            glm::vec3(0.0f, 1.15f, 2.9f),  // position
                            glm::vec3(0.0f, 1.0f, 0.0f));
}
