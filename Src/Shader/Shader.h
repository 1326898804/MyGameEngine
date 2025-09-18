//
// Created by Konodoki on 2025/8/10.
//

#ifndef MYGAMEENGINE_SHADER_H
#define MYGAMEENGINE_SHADER_H
#include <map>
#include <memory>
#include <string>
#include "SDL3/SDL.h"
#include "glad/glad.h"
#include "glm/glm.hpp"
class Shader {
    std::string vertexShaderSource;
    std::string fragmentShaderSource;
    unsigned int vertexShader;
    unsigned int fragmentShader;
    unsigned int shaderProgram;
public:
    Shader(const std::string &vertexShaderFile,const std::string &fragmentShaderFile);
    void BuildShader();
    void Use() const;
    void DestroyShader() const;
    void setBool(const std::string &name, bool value) const;
    void setInt(const std::string &name, int value) const;
    void setFloat(const std::string &name, float value) const;
    void setVec4(const std::string &name, float x, float y, float z, float w) const;
    void setVec3(const std::string &name, float x, float y, float z) const;
    void setMat4(const std::string &name,glm::mat4 mat4);
};
class ShaderManager{
    static std::shared_ptr<ShaderManager> instance;
    static std::map<std::string, std::shared_ptr<Shader>> shader_map;
public:
    static void Init();
    static std::shared_ptr<ShaderManager> Instance();
    static std::shared_ptr<Shader> LoadShader(const std::string &name,const std::string &vertexShaderFile,const std::string &fragmentShaderFile);
};
#endif // MYGAMEENGINE_SHADER_H
