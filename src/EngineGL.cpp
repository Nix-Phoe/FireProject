
#include "EngineGL.h"
#include "Scene.h"

#include "Materials/BaseMaterial/BaseMaterial.h"
#include "Materials/BaseMaterial/RotationMaterial.h"
#include "Materials/PhongMaterial/PhongMaterial.h"
#include "Materials/FireMaterial/FireMaterial.h"
#include "Materials/EclairageFeuMaterial/EclairageFeuMaterial.h"
#include "Materials/CielMaterial/CielMaterial.h"
#include "Materials/CactusMaterial/CactusMaterial.h"

#include "Texture2D.h"

bool EngineGL::init() {
    LOG_INFO << "Initializing Scene" << std::endl;

    glEnable(GL_DEPTH_TEST);
    glViewport(0, 0, m_Width, m_Height);
    setClearColor(glm::vec4(0.02, 0.02, 0.035, 1.0)); // ciel de nuit : le feu ressort
    myFBO = new FrameBufferObject("mainFBO", m_Width, m_Height);

    //ciel
    Texture2D *tCiel = new Texture2D(ObjPath + "Textures/ciel.jpg");
    CielMaterial *matCiel = new CielMaterial("Mat-ciel");
    matCiel->setTextures(tCiel);
    matCiel->setExposure(0.5f);

    Node *ciel = scene->getNode("ciel");
    ciel->setModel(scene->m_Models.get<ModelGL>(ObjPath + "Sphere.obj"));
    ciel->frame()->scale(glm::vec3(10000.0f));
    ciel->setMaterial(matCiel);
    scene->getSceneNode()->adopt(ciel);
   
    display = new Display("display");

    // =======================================================================
    // SCENE : FEU DE CAMP
    // Unites : 1 unite ~ 30 cm. Le feu est centre a l'origine, le sol a y = 0.
    // Toutes les valeurs ci-dessous peuvent etre modifiees librement.
    // =======================================================================
    const float PI = 3.14159265f;

    ModelGL *quad = scene->m_Models.get<ModelGL>(ObjPath + "Quad.obj");     // -1..1, UV 0..1
    ModelGL *dalle = scene->m_Models.get<ModelGL>(ObjPath + "Wall.obj");    // dalle 8 x 8, epaisseur 0.04

    // --- Lumiere du feu (partagee par tous les EclairageFeuMaterial)
    EclairageFeuMaterial::positionFeu = glm::vec3(0.0f, 0.45f, 0.0f);
    EclairageFeuMaterial::couleurFeu = glm::vec3(1.0f, 0.55f, 0.2f);
    EclairageFeuMaterial::puissanceFeu = 3.6f;
    EclairageFeuMaterial::couleurAmbiante = glm::vec3(0.05f, 0.06f, 0.10f);

    // --- Sol
    EclairageFeuMaterial *matSol = new EclairageFeuMaterial("terre", glm::vec3(1.0f), glm::vec3(0.55f, 0.14f, 0.02f), 0.02f);
    matSol->rayonBraises = 0.12f;
    matSol->setTextures(new Texture2D(ObjPath + "Textures/Ground090_4K-PNG_Color.png"),
                        new Texture2D(ObjPath + "Textures/Ground090_4K-PNG_NormalGL.png"),
                        6.0f); // repetitions de la texture sur le sol
    Node *sol = scene->getNode("Sol");
    sol->setModel(dalle);
    sol->frame()->translate(glm::vec3(0.0f, -0.22f, 0.0f)); // dessus de la dalle a y = 0
    sol->frame()->scale(glm::vec3(10.5f, 10.0f, 10.5f));        // 12 x 12
    sol->setMaterial(matSol);
    scene->getSceneNode()->adopt(sol);

    // --- Bois : trois modeles de branches reutilises, disposes en faisceau autour du feu
    EclairageFeuMaterial *matBois = new EclairageFeuMaterial("bois", glm::vec3(1.7f, 1.4f, 1.2f), glm::vec3(0.0f), 0.05f);
    matBois->setTextures(new Texture2D(ObjPath + "Textures/branches_couleur_2k.jpg"),
                         new Texture2D(ObjPath + "Textures/branches_normales_2k.png"));

    struct ModeleBranche {
        ModelGL *modele;
        glm::vec3 centre; // centre de la boite englobante, la longueur est selon z
        float longueur;
    };
    const ModeleBranche branches[] = {
        {scene->m_Models.get<ModelGL>(ObjPath + "branche1.obj"), glm::vec3(0.044f, 0.004f, -0.040f), 1.30f},
        {scene->m_Models.get<ModelGL>(ObjPath + "branche2.obj"), glm::vec3(0.033f, 0.069f, 0.002f), 1.04f},
        {scene->m_Models.get<ModelGL>(ObjPath + "branche3.obj"), glm::vec3(-0.023f, 0.037f, -0.077f), 0.78f},
    };

    struct Buche {
        int modele;
        float azimut, distance, hauteur, inclinaison; // degres pour les angles
        float longueur, epaisseur, roulis;
    };
    const Buche buches[] = {
        // faisceau : bout exterieur au sol, bout interieur releve vers le centre
        {1, 15.0f, 0.46f, 0.20f, 24.0f, 1.00f, 2.5f, 20.0f},
        {1, 70.0f, 0.47f, 0.21f, 26.0f, 0.95f, 2.6f, 80.0f},
        {2, 128.0f, 0.45f, 0.19f, 23.0f, 0.95f, 2.4f, 200.0f},
        {0, 190.0f, 0.46f, 0.22f, 28.0f, 1.00f, 1.9f, 130.0f},
        {1, 250.0f, 0.47f, 0.20f, 25.0f, 0.95f, 2.5f, 300.0f},
        {2, 312.0f, 0.45f, 0.21f, 27.0f, 0.95f, 2.3f, 45.0f},
        // petit bois presque a plat entre les buches
        {2, 100.0f, 0.40f, 0.06f, 6.0f, 0.65f, 1.6f, 10.0f},
        {1, 160.0f, 0.40f, 0.06f, 5.0f, 0.70f, 1.5f, 170.0f},
        {0, 280.0f, 0.36f, 0.07f, 7.0f, 0.70f, 1.2f, 250.0f},
    };
    int numeroBuche = 0;
    for (const Buche &b : buches) {
        const ModeleBranche &m = branches[b.modele];
        float azimut = glm::radians(b.azimut);
        Node *buche = scene->getNode("Buche" + std::to_string(numeroBuche++));
        buche->setModel(m.modele);
        buche->frame()->translate(glm::vec3(b.distance * std::sin(azimut), b.hauteur, b.distance * std::cos(azimut)));
        buche->frame()->rotate(glm::vec3(0.0f, 1.0f, 0.0f), azimut + PI); // z local vers le centre
        buche->frame()->rotate(glm::vec3(1.0f, 0.0f, 0.0f), -glm::radians(b.inclinaison));
        buche->frame()->rotate(glm::vec3(0.0f, 0.0f, 1.0f), glm::radians(b.roulis));
        buche->frame()->scale(glm::vec3(b.epaisseur, b.epaisseur, b.longueur / m.longueur));
        buche->frame()->translate(-m.centre);
        buche->setMaterial(matBois);
        scene->getSceneNode()->adopt(buche);
    }

    // --- Flammes : quads croises (2 par flamme, a 90 degres) pour etre vues
    // sous tous les angles. A adopter en DERNIER : melange additif, elles
    // doivent etre dessinees apres les objets opaques.
    // Un FireMaterial par quad (voir FireMaterial.h).
    struct Flamme {
        glm::vec3 position;
        float largeur, hauteur, decalage;
    };
    const Flamme flammes[] = {
        {glm::vec3(0.00f, 0.0f, 0.00f), 0.80f, 1.40f, 0.0f}, // flamme principale
        {glm::vec3(0.24f, 0.0f, 0.10f), 0.46f, 1.10f, 3.7f},
        {glm::vec3(-0.25f, 0.0f, -0.06f), 0.44f, 1.15f, 8.1f},
        {glm::vec3(0.04f, 0.0f, -0.24f), 0.40f, 0.95f, 12.9f},
        {glm::vec3(-0.13f, 0.0f, 0.23f), 0.40f, 0.80f, 17.3f},
        {glm::vec3(0.30f, 0.0f, -0.14f), 0.32f, 0.75f, 21.5f},
        {glm::vec3(-0.04f, 0.10f, 0.02f), 0.52f, 1.05f, 26.2f},
    };
    int n = 0;
    for (const Flamme &f : flammes) {
        for (int k = 0; k < 2; k++, n++) {
            Node *q = scene->getNode("Flamme" + std::to_string(n));
            q->setModel(quad);
            // La base visible de la flamme est a ~1/8 du bas du quad
            q->frame()->translate(f.position + glm::vec3(0.0f, 0.05f + 0.75f * f.hauteur, 0.0f));
            q->frame()->rotate(glm::vec3(0.0f, 1.0f, 0.0f), PI / 4.0f + k * PI / 2.0f);
            q->frame()->scale(glm::vec3(f.largeur, f.hauteur, 1.0f));
            q->setMaterial(new FireMaterial("feu" + std::to_string(n), f.decalage + 1.3f * k));
            scene->getSceneNode()->adopt(q);
        }
    }

    glm::vec3 centreLumiere(0.0f, 0.8f, 0.0f);
    Node *lumiere = scene->getNode("lumiere");
    lumiere->frame()->translate(centreLumiere);
    scene->getSceneNode()->adopt(lumiere);

    // cactus
    Texture2D *tCactusDiffus = new Texture2D(ObjPath + "Textures/cactus-couleur.jpg");
    Texture2D *tCactusNormals = new Texture2D(ObjPath + "Textures/cactus-normals.png");
    Texture2D *tCactusAlpha = new Texture2D(ObjPath + "Textures/cactus-alpha.png");
    Texture2D *tCactusTranslucency = new Texture2D(ObjPath + "Textures/cactus-translucency.png");

    const int nbTypes = 9;
    const int copiesParType = 2;
    const int totalCactus = nbTypes * copiesParType;
    float rayonBase = 2.5f;
    int indexInstance = 0;

    for (int typeIdx = 1; typeIdx <= nbTypes; ++typeIdx) {
        std::string nomType = "cactus" + std::to_string(typeIdx);
        auto modeleCactus = scene->m_Models.get<ModelGL>(ObjPath + nomType + ".obj");        

        for (int copie = 0; copie < copiesParType; ++copie) {
            float angle = (2.0f * PI * indexInstance) / static_cast<float>(totalCactus);
            float rayon = rayonBase + (copie == 0 ? -0.4f : 0.6f) + 0.15f * ((typeIdx % 3) - 1);
            glm::vec3 pos = centreLumiere + glm::vec3(rayon * std::cos(angle), -0.8f, rayon * std::sin(angle));
            std::string nomNoeud = nomType + "_inst" + std::to_string(copie);

            CactusMaterial *matCactus = new CactusMaterial("MatCactus-" + nomNoeud);
            matCactus->setTextures(tCactusDiffus, tCactusNormals, tCactusAlpha, tCactusTranslucency);

            Node *cactus = scene->getNode(nomNoeud);
            cactus->setModel(modeleCactus);
            cactus->frame()->translate(pos);
            // Orientation vers l'extérieur ou l'intérieur autour de l'axe Y
            cactus->frame()->rotate(glm::vec3(0.0f, 1.0f, 0.0f), -angle);
            cactus->setMaterial(matCactus);
            scene->getSceneNode()->adopt(cactus);

            ++indexInstance;
        }
    }

    // --- Camera : un peu au-dessus du feu, a quelques pas
    scene->camera()->lookAt(glm::vec3(0.0f, 0.55f, 0.0f),  // point vise
                            glm::vec3(0.0f, 1.15f, 2.9f),  // position de la camera
                            glm::vec3(0.0f, 1.0f, 0.0f));

    setupEngine();
   
    return (true);

}

void EngineGL::render() {
    glEnable(GL_DEPTH_TEST);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    myFBO->enable();
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); 
    for (unsigned int i = 0; i < allNodes->nodes.size(); i++)
        allNodes->nodes[i]->render();
    myFBO->disable();

    // Pass-through : copie myFBO à l'écran (NULL = framebuffer par défaut)
    display->apply(myFBO, NULL);
    // TP précédent, à réactiver plus tard : bloom->apply(myFBO, NULL);
}

void EngineGL::animate(const float elapsedTime) {
    // Animate each node
    for (unsigned int i = 0; i < allNodes->nodes.size(); i++) {
        allNodes->nodes[i]->animate(elapsedTime);
    }

    // Update Camera Buffer
    scene->camera()->updateBuffer();
}

void EngineGL::onWindowResize(int w, int h) {
    
    m_Width = w;
    m_Height = h;
    myFBO->resizeFBO(w, h);
    glViewport(0, 0, w, h);
    float ratio = (float)w / (float)h;

    scene->resizeViewport(w, h);
    scene->camera()->setPerspectiveProjection(glm::radians(45.0f), ratio, 1.0f, 2000.0f);
}

void EngineGL::setClearColor(glm::vec4 color) {
    glClearColor(color.x, color.y, color.z, color.w);
}

void EngineGL::displayInterface() {
    if (myFBO) {
        if (ImGui::BeginMainMenuBar()) {
            if (ImGui::BeginMenu("FBOs")) {
                ImGui::MenuItem(myFBO->getName().c_str(), NULL, &(myFBO->show_interface));
                ImGui::EndMenu();
            }
            ImGui::EndMainMenuBar();
        }

        myFBO->displayInterface();
    }
}

// Message callbck error for getting OpenGL problems
// All credits to https://github.com/fendevel/Guide-to-Modern-OpenGL-Functions/blob/master/README.md#gltexture
void message_callback(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, GLchar const *message, void const *user_param) {
    auto const src_str = [source]() {
        switch (source) {
        case GL_DEBUG_SOURCE_API: return "API";
        case GL_DEBUG_SOURCE_WINDOW_SYSTEM: return "WINDOW SYSTEM";
        case GL_DEBUG_SOURCE_SHADER_COMPILER: return "SHADER COMPILER";
        case GL_DEBUG_SOURCE_THIRD_PARTY: return "THIRD PARTY";
        case GL_DEBUG_SOURCE_APPLICATION: return "APPLICATION";
        case GL_DEBUG_SOURCE_OTHER: return "OTHER";
        default: return "";
        }
    }();

    auto const type_str = [type]() {
        switch (type) {
        case GL_DEBUG_TYPE_ERROR: return "ERROR";
        case GL_DEBUG_TYPE_DEPRECATED_BEHAVIOR: return "DEPRECATED_BEHAVIOR";
        case GL_DEBUG_TYPE_UNDEFINED_BEHAVIOR: return "UNDEFINED_BEHAVIOR";
        case GL_DEBUG_TYPE_PORTABILITY: return "PORTABILITY";
        case GL_DEBUG_TYPE_PERFORMANCE: return "PERFORMANCE";
        case GL_DEBUG_TYPE_MARKER: return "MARKER";
        case GL_DEBUG_TYPE_OTHER: return "OTHER";
        default: return "";
        }
    }();

    auto const severity_str = [severity]() {
        switch (severity) {
        case GL_DEBUG_SEVERITY_NOTIFICATION: return "NOTIFICATION";
        case GL_DEBUG_SEVERITY_LOW: return "LOW";
        case GL_DEBUG_SEVERITY_MEDIUM: return "MEDIUM";
        case GL_DEBUG_SEVERITY_HIGH: return "HIGH";
        default: return "";
        }
    }();
    LOG_INFO << src_str << ", " << type_str << ", " << severity_str << ", " << id << ": " << message << '\n';
}

EngineGL::EngineGL(int width, int height) {
    m_Width = width;
    m_Height = height;

    myFBO = NULL;
    display = NULL;
    flou = NULL;  // non instancié pour l'instant (voir init())
    bloom = NULL; // non instancié pour l'instant (voir init())
    allNodes = NULL;

    scene = Scene::getInstance();
    scene->resizeViewport(m_Width, m_Height);
}

EngineGL::~EngineGL() {}

void EngineGL::setupEngine() {
    glEnable(GL_DEBUG_OUTPUT);
    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
    glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DEBUG_SEVERITY_NOTIFICATION, 0, nullptr, GL_FALSE);
    glDebugMessageCallback(message_callback, nullptr);

    this->allNodes = new NodeCollector();
    allNodes->collect(scene->getRoot());

    LOG_INFO << "initialisation complete" << std::endl;
}
