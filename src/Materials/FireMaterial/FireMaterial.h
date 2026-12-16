#ifndef _FireMaterial_
#define _FireMaterial_

#include "MaterialGL.h"

// Flamme animee sur un quad, en melange additif.
// Un materiau par quad : chacun garde son propre temps, donc sa propre forme.
class FireMaterial : public MaterialGL {
public:
    FireMaterial(const std::string &name, float decalage);

    void render(Node *o) override;

    void animate(Node *o, const float elapsedTime) override;

private:
    GLProgram *vp;
    GLProgram *fp;
    GLint l_Model, l_View, l_Proj, l_Temps;

    float m_Temps; // secondes
};

#endif
