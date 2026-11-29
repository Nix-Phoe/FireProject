
#include "EngineGL.h"
#include "Scene.h"

#include "Materials/BaseMaterial/BaseMaterial.h"
#include "Materials/BaseMaterial/RotationMaterial.h"
#include "Materials/PhongMaterial/PhongMaterial.h"
#include "Materials/TextureMaterial/TextureMaterial.h"


#include "Texture2D.h"

bool EngineGL::init() {
    LOG_INFO << "Initializing Scene" << std::endl;

    glEnable(GL_DEPTH_TEST);
    glViewport(0, 0, m_Width, m_Height);
    setClearColor(glm::vec4(0.5, 0.5, 0.5, 1.0));
    myFBO = new FrameBufferObject("mainFBO", m_Width, m_Height);


    // LES EFFETS POSTPROCESSING
    // Display = simple passage (pass-through) du contenu de myFBO vers l'écran.
    display = new Display("display");
    // TP précédent, à réactiver plus tard (Flou/Bloom désactivés pour la base vide)
    // flou = new Flou("flou", m_Width, m_Height);
    // bloom = new Bloom("bloom", m_Width, m_Height);

    // ===================================================================
    // TP précédent, à remplacer par la scène du feu de camp
    // (bunny texturé, noeud pivot A + lumière en orbite, mur/sol en briques)
    // NB : PhongMaterial et TextureMaterial vont chercher le noeud "lumiere"
    //      dans leur constructeur -> il faudra recréer ce noeud avant
    //      d'instancier un de ces matériaux dans la nouvelle scène.
    // ===================================================================
    // // TP 2 *******************************************
    //
    // // Création d'un materiau de Base
    // BaseMaterial *material = new BaseMaterial("IMN401-TP2");
    // //BaseMaterial *material2 = new BaseMaterial("IMN401-TP2");
    //
    // Texture2D *texturebunny = new Texture2D(ObjPath + "Textures/Bunny1.png");
    // Texture2D *texturebunny2 = new Texture2D(ObjPath + "Textures/Bunny2.png");
    // Texture2D *texturebunny3 = new Texture2D(ObjPath + "Textures/Bunny_N.png");
    // TextureMaterial *bunny1texmat = new TextureMaterial("bunny");
    // bunny1texmat->setTextures(texturebunny,texturebunny2,texturebunny3);
    //
    // // d'un objet, méthode détaillée
    // Node *bunny = scene->getNode("Bunny");
    // bunny->setModel(scene->m_Models.get<ModelGL>(ObjPath + "Bunny.obj"));
    // bunny->frame()->scale(glm::vec3(30.0));
    // bunny->setMaterial(bunny1texmat);
    // scene->getSceneNode()->adopt(bunny);//Bunny base son repère par rapport à la scène
    //
    // Node *A = scene->getNode("A");
    // A->setMaterial(new RotationMaterial("jetourne"));
    // scene->getSceneNode()->adopt(A); // A base son repère par rapport à bunny
    // /*
    // Node *L = scene->getNode("L");
    // L->setModel(scene->m_Models.get<ModelGL>(ObjPath + "sphere.obj"));
    // L->frame()->translate(glm::vec3(0.2f,0.0f,0.0f));
    // L->frame()->scale(glm::vec3(0.1));
    // L->setMaterial(material2);
    // A->adopt(L);//L se base par rapport à A
    // */
    //
    // //La lumièeeeeeeeeeeeeere :
    // //  EngineGL.cpp, dans init(), avant setupEngine()
    // Node *lumiere = scene->getNode("lumiere");
    // lumiere->setModel(scene->m_Models.get<ModelGL>(ObjPath + "sphere.obj"));
    // lumiere->frame()->translate(glm::vec3(5.0f, 0.0f, 0.0f)); // (0,5,0), l'ancien P
    // lumiere->frame()->scale(glm::vec3(0.8));
    // lumiere->setMaterial(new BaseMaterial("lumiere")); // nouvelle instance
    // A->adopt(lumiere);
    //
    //
    // //THe wallllllllllllll
    //
    // Texture2D *textureSol = new Texture2D(ObjPath + "Textures/BrickL.png");
    // Texture2D *textureSolN = new Texture2D(ObjPath + "Textures/BrickL_n.png");
    // TextureMaterial *sol1texmat = new TextureMaterial("sol");
    // sol1texmat->setTextures(textureSol, textureSol, textureSolN);
    //
    // Node *sol = scene->getNode("Sol");
    // sol->setModel(scene->m_Models.get<ModelGL>(ObjPath + "wall.obj"));
    // sol->frame()->translate(glm::vec3(0.0f, -2.2f, 0.0f));
    // sol->frame()->scale(glm::vec3(2));
    // sol->setMaterial(sol1texmat);
    // scene->getSceneNode()->adopt(sol);
    // ===================================================================

    setupEngine();
    // TP précédent, à remplacer par la scène du feu de camp
    // //A->setMaterial(new RotationMaterial("Rotation"));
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