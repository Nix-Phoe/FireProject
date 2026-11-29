#version 460

layout(location = 0) out vec4 Color;
in VTF {
    vec3 couleur;
};

void main() {

    //Color = vec4(0.2, 0.4, 0.7, 1.0); //Je crois que ca c'est la couleur bleu affiché maintenant
    Color = vec4(couleur, 1.0);//ca maintenant c'est la couleur des normales des sommets
}