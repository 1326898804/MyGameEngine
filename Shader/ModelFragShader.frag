#version 330 core
struct Light {
    vec3 position;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

out vec4 FragColor;

in vec3 Normal;
in vec2 TexCoord;
in vec3 FragPos;

uniform Light light;
uniform vec3 viewPos;
uniform sampler2D diffuse_0;
uniform sampler2D specular_0;
void main()
{
    //固定光源位置，这个位置刚好是天空盒太阳位置
//    light.position = FragPos + vec3(-10.0f,10.0f,-10.0f);
    // ambient
    vec3 ambient = light.ambient * vec3(texture(diffuse_0, TexCoord));
    //diffuse
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(light.position - FragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = light.diffuse * diff * vec3(texture(diffuse_0, TexCoord));
    //specular
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 36);
    vec3 specular = light.specular * spec * vec3(texture(specular_0, TexCoord));

    vec3 result = ambient + diffuse + specular;
    FragColor =vec4(result, 1.0);
}