#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;

out vec3 FragPos;
out vec3 Normal;

uniform mat4 uM;
uniform mat4 uV;
uniform mat4 uP;
uniform mat3 uNormalMatrix;

void main()
{
    FragPos = vec3(uM * vec4(aPos, 1.0));
    
    // Koristimo normal matricu za pravilnu transformaciju normala
    Normal = uNormalMatrix * aNormal;
    
    gl_Position = uP * uV * vec4(FragPos, 1.0);
}