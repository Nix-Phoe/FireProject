#include "Bloom.h"
#include <glm/gtc/type_ptr.hpp>

Bloom::Bloom(std::string name, int width, int height) : EffectGL(name) {
    vp = new GLProgram(EffectPath + "common/Effect-VS.glsl", GL_VERTEX_SHADER);
    fpSeuil = new GLProgram(EffectPath + "Bloom/Seuil-FS.glsl", GL_FRAGMENT_SHADER);
    fpCombine = new GLProgram(EffectPath + "Bloom/Combine-FS.glsl", GL_FRAGMENT_SHADER);

    m_ProgramPipeline->useProgramStage(vp, GL_VERTEX_SHADER_BIT);
    m_ProgramPipeline->useProgramStage(fpSeuil, GL_FRAGMENT_SHADER_BIT);
    m_ProgramPipeline->link();
    m_ProgramPipeline->printInfoLog();

    l_TextureSeuil = glGetUniformLocation(fpSeuil->getId(), "myFBO");
    l_Seuil = glGetUniformLocation(fpSeuil->getId(), "seuil");

    l_TextureSrcCombine = glGetUniformLocation(fpCombine->getId(), "texSrc");
    l_TextureBloomCombine = glGetUniformLocation(fpCombine->getId(), "texBloom");
    l_Intensite = glGetUniformLocation(fpCombine->getId(), "intensite");

    FBO1 = new FrameBufferObject("bloomFBO1", width, height);
    FBO2 = new FrameBufferObject("bloomFBO2", width, height);

    flou = new Flou("flouInterne", width, height); // le flou de l'étape précédente
}

Bloom::~Bloom() {}

void Bloom::apply(FrameBufferObject *src, FrameBufferObject *target) {

    // ---- Passe 1 : seuil, src -> FBO1 ----
    glProgramUniformHandleui64ARB(fpSeuil->getId(), l_TextureSeuil, src->getColorTexture()->getHandle());
    glProgramUniform1f(fpSeuil->getId(), l_Seuil, seuil);

    FBO1->enable();
    glDisable(GL_DEPTH_TEST);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    m_ProgramPipeline->useProgramStage(fpSeuil, GL_FRAGMENT_SHADER_BIT);
    m_ProgramPipeline->bind();
    drawQuad();
    m_ProgramPipeline->release();
    FBO1->disable();

    // ---- Passe 2 : flou de FBO1 -> FBO2 (réutilise Flou tel quel) ----
    flou->apply(FBO1, FBO2);

    // ---- Passe 3 : src + FBO2 -> target ----
    glProgramUniformHandleui64ARB(fpCombine->getId(), l_TextureSrcCombine, src->getColorTexture()->getHandle());
    glProgramUniformHandleui64ARB(fpCombine->getId(), l_TextureBloomCombine, FBO2->getColorTexture()->getHandle());
    glProgramUniform1f(fpCombine->getId(), l_Intensite, intensite);

    if (target) target->enable();
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    m_ProgramPipeline->useProgramStage(fpCombine, GL_FRAGMENT_SHADER_BIT);
    m_ProgramPipeline->bind();
    drawQuad();
    m_ProgramPipeline->release();
    if (target) target->disable();
}

void Bloom::animate(const float elapsedTime) {}

void Bloom::displayInterface() {
    ImGui::SliderFloat("Seuil bloom", &seuil, 0.0f, 2.0f);
    ImGui::SliderFloat("Intensite bloom", &intensite, 0.0f, 5.0f);
}