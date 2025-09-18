//
// Created by Konodoki on 2025/8/10.
//
#include <fstream>
#include <iostream>
#include <sstream>

#include "Shader.h"
#include "glm/gtc/type_ptr.hpp"
Shader::Shader(const std::string &vertexShaderFile, const std::string &fragmentShaderFile){
    std::fstream file;
    file.open(vertexShaderFile,std::ios::in);
    std::stringstream str1;
    str1<<file.rdbuf();
    vertexShaderSource = str1.str();
    file.close();
    file.open(fragmentShaderFile,std::ios::in);
    std::stringstream str2;
    str2<<file.rdbuf();
    fragmentShaderSource=str2.str();
    file.close();
}
void Shader::BuildShader() {
    int success;
    char infoLog[512];
    // SDL_Log("%s\n",vertexShaderSource.c_str());
    // SDL_Log("%s\n",fragmentShaderSource.c_str());
    vertexShader = glCreateShader(GL_VERTEX_SHADER);
    const char *vertex_source[]={
        vertexShaderSource.c_str()
    };
    const char *frag_source[]={
        fragmentShaderSource.c_str()
    };
    glShaderSource(vertexShader, 1, vertex_source, NULL);
    glCompileShader(vertexShader);
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if(!success)
    {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        SDL_Log("ERROR::SHADER::VERTEX::COMPILATION_FAILED\n%s",infoLog);
    };
    fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, frag_source, NULL);
    glCompileShader(fragmentShader);
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if(!success)
    {
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        SDL_Log("ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n%s",infoLog);
    };
    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    glUseProgram(shaderProgram);
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if(!success)
    {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        SDL_Log("ERROR::SHADER::PROGRAM::LINKING_FAILED\n%s",infoLog);
    }else {
        SDL_Log("着色器编译成功!id:%d",shaderProgram);
    }
}
void Shader::Use() const {
    glUseProgram(shaderProgram);
}
void Shader::DestroyShader() const {
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
    glDeleteProgram(shaderProgram);
}
void Shader::setBool(const std::string &name, bool value) const {
    glUniform1i(glGetUniformLocation(shaderProgram, name.c_str()), static_cast<int>(value));
}
void Shader::setInt(const std::string &name, int value) const {
    glUniform1i(glGetUniformLocation(shaderProgram, name.c_str()), value);
}
void Shader::setFloat(const std::string &name, float value) const {
    glUniform1f(glGetUniformLocation(shaderProgram, name.c_str()), value);
}
void Shader::setVec4(const std::string &name, float x,float y,float z,float w) const {
    glUniform4f(glGetUniformLocation(shaderProgram, name.c_str()), x,y,z,w);
}
void Shader::setVec3(const std::string &name, float x, float y, float z) const {
    int modelLoc = glGetUniformLocation(shaderProgram, name.c_str());
    glUniform3f(modelLoc, x,y,z);
}
void Shader::setMat4(const std::string &name,glm::mat4 mat4){
    int modelLoc = glGetUniformLocation(shaderProgram, name.c_str());
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(mat4));
}
std::shared_ptr<ShaderManager> ShaderManager::instance=nullptr;
std::map<std::string, std::shared_ptr<Shader>> ShaderManager::shader_map;
void ShaderManager::Init() {
    instance=std::make_shared<ShaderManager>();
}
std::shared_ptr<ShaderManager> ShaderManager::Instance() {
    return instance;
}
std::shared_ptr<Shader> ShaderManager::LoadShader(const std::string &name, const std::string &vertexShaderFile,
                                                  const std::string &fragmentShaderFile) {
    if (shader_map.contains(name)) {
        return shader_map[name];
    }
    std::shared_ptr<Shader> shader=std::make_shared<Shader>(vertexShaderFile,fragmentShaderFile);
    shader->BuildShader();
    shader_map[name]=shader;
    return shader;
}

