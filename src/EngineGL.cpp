
#include "EngineGL.h"
#include "Scene.h"

#include "Materials/BaseMaterial/BaseMaterial.h"
#include "Materials/BaseMaterial/RotationMaterial.h"
#include "Materials/PhongMaterial/PhongMaterial.h"
#include "Materials/TextureMaterial/TextureMaterial.h"
#include "Materials/FireMaterial/FireMaterial.h"
#include "Materials/EclairageFeuMaterial/EclairageFeuMaterial.h"
#include "Materials/CielMaterial/CielMaterial.h"


#include "Texture2D.h"

bool EngineGL::init() {
    LOG_INFO << "Initializing Scene" << std::endl;

    glEnable(GL_DEPTH_TEST);
    glViewport(0, 0, m_Width, m_Height);
    setClearColor(glm::vec4(0.02, 0.02, 0.035, 1.0)); // ciel de nuit : le feu ressort
    myFBO = new FrameBufferObject("mainFBO", m_Width, m_Height);

    Texture2D *tCiel = new Texture2D(ObjPath + "Textures/ciel.jpg");
    //TextureMaterial *matCiel = new TextureMaterial("Mat-ciel");
    CielMaterial *matCiel = new CielMaterial("Mat-ciel");
    matCiel->setTextures(tCiel);

    Node *ciel = scene->getNode("ciel");
    ciel->setModel(scene->m_Models.get<ModelGL>(ObjPath + "Sphere.obj"));
    ciel->frame()->scale(glm::vec3(1000.0f));
    ciel->setMaterial(matCiel);
    scene->getSceneNode()->adopt(ciel);
   
    display = new Display("display");

    // =======================================================================
    // SCENE : FEU DE CAMP
    // Unites : 1 unite ~ 30 cm. Le feu est centre a l'origine, le sol a y = 0.
    // Toutes les valeurs ci-dessous peuvent etre modifiees librement.
    // =======================================================================
    const float PI = 3.14159265f;

    ModelGL *sphere = scene->m_Models.get<ModelGL>(ObjPath + "Sphere.obj"); // rayon 0.5
    ModelGL *quad = scene->m_Models.get<ModelGL>(ObjPath + "Quad.obj");     // -1..1, UV 0..1
    ModelGL *dalle = scene->m_Models.get<ModelGL>(ObjPath + "Wall.obj");    // dalle 8 x 8, epaisseur 0.04

    // --- Lumiere du feu (partagee par tous les EclairageFeuMaterial)
    EclairageFeuMaterial::positionFeu = glm::vec3(0.0f, 0.35f, 0.0f);
    EclairageFeuMaterial::couleurFeu = glm::vec3(1.0f, 0.55f, 0.2f);
    EclairageFeuMaterial::puissanceFeu = 2.2f;
    EclairageFeuMaterial::couleurAmbiante = glm::vec3(0.05f, 0.06f, 0.10f);

    // --- Materiaux (un seul par type, partage par tous les noeuds du type)
    EclairageFeuMaterial *matSol = new EclairageFeuMaterial("terre", glm::vec3(0.20f, 0.16f, 0.12f), glm::vec3(0.0f), 0.02f);
    EclairageFeuMaterial *matBraises = new EclairageFeuMaterial("braises", glm::vec3(0.10f, 0.05f, 0.02f), glm::vec3(0.9f, 0.28f, 0.05f), 0.0f);

    

    
    // --- Texture du sol:
    Texture2D *texturesol1 = new Texture2D(ObjPath + "Textures/Ground090_1K-PNG_Color.png");
    Texture2D *texturesolN = new Texture2D(ObjPath + "Textures/Ground090_1K-PNG_NormalGL.png"); // La texture de la normale 
    // --- Sol
    TextureMaterial *sol1texmat = new TextureMaterial("sol");
    sol1texmat->setTextures(texturesol1, texturesol1, texturesolN);
    Node *sol = scene->getNode("Sol");
    sol->setModel(dalle);
    sol->frame()->translate(glm::vec3(0.0f, -0.02f, 0.0f)); // dessus de la dalle a y = 0
    sol->frame()->scale(glm::vec3(1.5f, 1.0f, 1.5f));        // 12 x 12
    sol->setMaterial(sol1texmat);
    scene->getSceneNode()->adopt(sol);

    // --- Lit de braises : disque tres aplati qui brille seul (emission)
    Node *braises = scene->getNode("Braises");
    braises->setModel(sphere);
    braises->frame()->translate(glm::vec3(0.0f, 0.02f, 0.0f));
    braises->frame()->scale(glm::vec3(1.2f, 0.10f, 1.2f));
    braises->setMaterial(matBraises);
    scene->getSceneNode()->adopt(braises);

    // --- Bois et pierres : a venir (assets textures + normal maps)

    // --- Flammes : quads croises (2 par flamme, a 90 degres) pour etre vues
    // sous tous les angles. A adopter en DERNIER : melange additif, elles
    // doivent etre dessinees apres les objets opaques.
    // Un FireMaterial par quad (voir FireMaterial.h).
    struct Flamme {
        glm::vec3 position;
        float largeur, hauteur, decalage;
    };
    const Flamme flammes[] = {
        {glm::vec3(0.00f, 0.0f, 0.00f), 0.38f, 0.85f, 0.0f}, // flamme principale
        {glm::vec3(0.15f, 0.0f, 0.08f), 0.26f, 0.60f, 3.7f},
        {glm::vec3(-0.14f, 0.0f, -0.06f), 0.24f, 0.55f, 8.1f},
        {glm::vec3(0.02f, 0.0f, -0.16f), 0.22f, 0.45f, 12.9f},
    };
    int n = 0;
    for (const Flamme &f : flammes) {
        for (int k = 0; k < 2; k++, n++) {
            Node *q = scene->getNode("Flamme" + std::to_string(n));
            q->setModel(quad);
            // La base visible de la flamme est a ~1/8 du bas du quad
            q->frame()->translate(f.position + glm::vec3(0.0f, 0.05f + 0.75f * f.hauteur, 0.0f));
            q->frame()->rotate(glm::vec3(0.0f, 1.0f, 0.0f), k * PI / 2.0f);
            q->frame()->scale(glm::vec3(f.largeur, f.hauteur, 1.0f));
            q->setMaterial(new FireMaterial("feu" + std::to_string(n), f.decalage + 1.3f * k));
            scene->getSceneNode()->adopt(q);
        }
    }

    // --- Camera : un peu au-dessus du feu, a quelques pas
    scene->camera()->lookAt(glm::vec3(0.0f, 0.5f, 0.0f),  // point vise
                            glm::vec3(0.0f, 2.2f, 4.5f),  // position de la camera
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