#version 330 core
struct Material {
    vec3 ambient;//ambient材质向量定义了在环境光照下这个表面反射的是什么颜色，通常与表面的颜色相同
    vec3 diffuse;//diffuse材质向量定义了在漫反射光照下表面的颜色。漫反射颜色（和环境光照一样）也被设置为我们期望的物体颜色。
    vec3 specular;//specular材质向量设置的是表面上镜面高光的颜色（或者甚至可能反映一个特定表面的颜色）。
    float shininess;//shininess影响镜面高光的散射/半径。
};
struct Light {
    vec3 position;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

out vec4 FragColor;

in vec3 Normal;
in vec3 TexCoord;
in vec3 FragPos;

uniform Material material;
uniform Light light;
uniform vec3 viewPos;
uniform samplerCube texture1;
uniform samplerCube texture2;
void main()
{
    //固定光源位置，这个位置刚好是天空盒太阳位置
//    light.lightPos = FragPos + vec3(-10.0f,10.0f,-10.0f);
    // ambient
    vec3 ambient = light.ambient * material.ambient;
    //diffuse
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(light.position - FragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = light.diffuse * (diff * material.diffuse);
    //specular
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    vec3 specular = light.specular * (spec * material.specular);

    vec3 result = ambient + diffuse + specular;
    FragColor = mix(texture(texture1, TexCoord), texture(texture2, TexCoord), 0.2)* vec4(result, 1.0);
}