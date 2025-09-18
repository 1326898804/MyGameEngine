#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoord;

out vec3 Normal;
out vec2 TexCoord;
out vec3 FragPos;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform sampler2D normals_0;
void main()
{
    gl_Position = projection * view * model * vec4(aPos, 1.0);
    TexCoord = aTexCoord;
    mat3 inv = mat3(transpose(inverse(model)));
    vec3 tangentNormal = vec3(texture(normals_0, TexCoord)) * 2.0 - 1.0;
    Normal = inv * (aNormal+tangentNormal*0.4);
//    Normal = inv * (aNormal);
    FragPos = vec3(model * vec4(aPos, 1.0));
}