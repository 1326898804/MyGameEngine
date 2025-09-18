#version 330 core
out vec4 FragColor;

in vec3 ourColor;
in vec3 TexCoord;

uniform samplerCube texture1;
uniform samplerCube texture2;
void main()
{
    FragColor = mix(texture(texture1, TexCoord), texture(texture2, TexCoord), 0.2);
}