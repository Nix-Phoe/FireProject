#ifndef _ENGINE_GL_H
#define _ENGINE_GL_H

#include "Effects/Display/Display.h"
#include "FrameBufferObject.h"
#include "NodeCollector.h"
#include "Scene.h"
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <string>

class EngineGL {
public:
    EngineGL(int width, int height);

    ~EngineGL();

    bool init();

    void render();

    void animate(const float elapsedTime);

    void onWindowResize(int w, int h);

    int getWidth() { return m_Width; };

    int getHeight() { return m_Height; };

    void setClearColor(glm::vec4 color);

    virtual void setupEngine();

    virtual void displayInterface();

protected:
    int m_Width;
    int m_Height;

    Scene *scene;

    NodeCollector *allNodes;

    // La scene est dessinee dans myFBO, puis recopiee a l'ecran par display
    FrameBufferObject *myFBO;
    Display *display;
};
#endif
