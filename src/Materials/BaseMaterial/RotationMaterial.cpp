#include "RotationMaterial.h"
#include "Node.h"

RotationMaterial::RotationMaterial(std::string name) : MaterialGL(name) {}

RotationMaterial::~RotationMaterial() {}

void RotationMaterial::render(Node *o) {
    // vide : rien à dessiner
}

void RotationMaterial::animate(Node *o, const float elapsedTime) {
    o->frame()->rotate(glm::vec3(0.0f, 1.0f, 0.0f), 0.001f * elapsedTime);
}