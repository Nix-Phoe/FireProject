#version 460

uniform mat4 Model;//location0
uniform mat4 View;//location1
uniform mat4 Proj;//location2

//les uniforms d'animation:
uniform float temps;
uniform float amplitude; 
//uniform float vitesse;



out gl_PerVertex {
    vec4 gl_Position;
    float gl_PointSize;
    float gl_ClipDistance[];
};

out VTF {
    vec3 couleur;
};

//out vec3 pos_fragment;//celui qui va contenir la couleur (RGB 3 valeur c'est pourquoi qu'on a écrit 3)
layout(location = 0) in vec3 Position; //ici c'est le layout de la position
layout(location = 2) in vec3 Normale; // Ici je prend dans la location 2 les vecteurs normal

//variable de la lumière:
//uniform vec3 posLum; //valeur de la lumière
//const float kd = 0.8;//constante pour le diffus 
//const float ka = 0.4;//constante pour l'ambiante 

void main() {
  
   
    //vec3 Positionanimee = Position.xyz + (Normale.xyz * amplitude * sin(temps));
    //vec3 N = normalize(Normale);//direction de l'objet dont la lumière va en dépendre 
    //vec3 L = normalize(posLum - Position); //direction de la lumière 

    //float diffus = kd * max(dot(N,L),0.0) ;
    
    gl_Position = Proj * View * Model * vec4(Position, 1.0);
    couleur = vec3(1.0f,1.0f,1.0f);

}