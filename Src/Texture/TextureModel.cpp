//
// Created by Konodoki on 2025/8/14.
//

#include "TextureModel.h"

#include "stb_image.h"

class Shader;
TextureModel::~TextureModel() {
    for (auto id:DIFFUSE_texture_id) {
        glDeleteTextures(1,&id);
    }
    for (auto id:NORMALS_texture_id) {
        glDeleteTextures(1,&id);
    }
    for (auto id:SPECULAR_texture_id) {
        glDeleteTextures(1,&id);
    }
}
TextureModel::TextureModel(const std::string &name,const std::vector<std::string>& DIFFUSE_files, const std::vector<std::string>& NORMALS_files,
                           const std::vector<std::string>& SPECULAR_files) {
    //DIFFUSE
    for (const auto& diffuse_file : DIFFUSE_files){
        unsigned int texture_id=load_texture_2d_(name, diffuse_file.c_str());
        DIFFUSE_texture_id.push_back(texture_id);
    }
    //NORMALS_files
    for (const auto& normals_file : NORMALS_files){
        unsigned int texture_id=load_texture_2d_(name, normals_file.c_str());
        NORMALS_texture_id.push_back(texture_id);
    }
    //SPECULAR
    for (const auto& specular_file : SPECULAR_files){
        unsigned int texture_id=load_texture_2d_(name, specular_file.c_str());
        SPECULAR_texture_id.push_back(texture_id);
    }
}
void TextureModel::ActivateTexture(Shader *shader) const {
    int texture_count=0;
    const std::string diffuse_texture_name="diffuse_";
    const std::string normals_texture_name="normals_";
    const std::string specular_texture_name="specular_";
    //逐个激活
    for (int i = 0;i<DIFFUSE_texture_id.size();i++) {
        std::string name=diffuse_texture_name+std::to_string(i);
        shader->setInt(name,texture_count);
        glActiveTexture(GL_TEXTURE0+texture_count);
        glBindTexture(GL_TEXTURE_2D,DIFFUSE_texture_id[i]);
        texture_count++;
    }
    for (int i = 0;i<NORMALS_texture_id.size();i++) {
        std::string name=normals_texture_name+std::to_string(i);
        shader->setInt(name,texture_count);
        glActiveTexture(GL_TEXTURE0+texture_count);
        glBindTexture(GL_TEXTURE_2D,NORMALS_texture_id[i]);
        texture_count++;
    }
    for (int i = 0;i<SPECULAR_texture_id.size();i++) {
        std::string name=specular_texture_name+std::to_string(i);
        shader->setInt(name,texture_count);
        glActiveTexture(GL_TEXTURE0+texture_count);
        glBindTexture(GL_TEXTURE_2D,SPECULAR_texture_id[i]);
        texture_count++;
    }
}
unsigned long TextureModel::load_texture_2d_(const std::string &name,const char *img_path) {
    std::string full_path="Asset/Model/"+name+"/"+std::string(img_path);
    unsigned int texture_id_;
    glGenTextures(1, &texture_id_);
    glBindTexture(GL_TEXTURE_2D, texture_id_);
    int width, height, nrChannels;
    unsigned char *data = stbi_load(full_path.c_str(), &width, &height, &nrChannels, 0);
    if (data)
    {
        GLint format = GL_RGB;
        if (full_path.ends_with(".png"))
            format=GL_RGBA;
        SDL_Log("加载贴图%s成功,id:%u",full_path.c_str(),texture_id_);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        throw std::runtime_error("Failed to load texture");
    }
    stbi_image_free(data);
    return texture_id_;
}