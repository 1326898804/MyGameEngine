//
// Created by Konodoki on 2025/8/10.
//

#include "Texture.h"
#include <ranges>
#include <sstream>
#include <stdexcept>
#define STB_IMAGE_IMPLEMENTATION
#include "SDL3/SDL_log.h"
#include "TextureModel.h"
#include "stb_image.h"
TextureBase::~TextureBase() {
    glDeleteTextures(1,&texture_id_);
}
void TextureBase::ActivateTexture(size_t sort) {}
Texture2D::Texture2D(const std::string &file) {
    class_name="Texture2D";
    glGenTextures(1,&texture_id_);
    glBindTexture(GL_TEXTURE_2D, texture_id_);
    // set the texture wrapping parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);	// set texture wrapping to GL_REPEAT (default wrapping method)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    // set texture filtering parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    int width, height, nrChannels;
    unsigned char *data = stbi_load(file.c_str(), &width, &height, &nrChannels, 0);
    if (data)
    {
        GLint format = GL_RGB;
        if (file.ends_with(".png"))
            format=GL_RGBA;
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        throw std::runtime_error("Failed to load texture");
    }
    stbi_image_free(data);
}
void Texture2D::ActivateTexture(size_t sort) {
    TextureBase::ActivateTexture(sort);
    assert(sort<=31);
    if (texture_id_==0) {
        throw std::runtime_error("Load Texture before you ActivateTexture!");
    }
    glActiveTexture(GL_TEXTURE0+sort);
    glBindTexture(GL_TEXTURE_2D,texture_id_);
}
TextureCube::TextureCube(std::vector<const char *> files) {
    class_name="TextureCube";
    assert(files.size()==6);
    glGenTextures(1, &texture_id_);
    glBindTexture(GL_TEXTURE_CUBE_MAP, texture_id_);
    int width, height, nrChannels;
    for (unsigned int i = 0; i < files.size(); i++) {
        unsigned char* data = stbi_load(files[i], &width, &height, &nrChannels, 0);
        if (data) {
            GLint format = GL_RGB;
            if (std::string(files[i]).ends_with(".png"))
                format=GL_RGBA;
            glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
            stbi_image_free(data);
        }
        else {
            SDL_Log("Cubemap texture failed to load at path:%s",files[i]);
            stbi_image_free(data);
        }
    }
    glGenerateMipmap(texture_id_);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);;
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);;
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);;
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);;
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);;
}
void TextureCube::ActivateTexture(size_t sort) {
    TextureBase::ActivateTexture(sort);
    assert(sort<=31);
    if (texture_id_==0) {
        throw std::runtime_error("Load Texture before you ActivateTexture!");
    }
    glActiveTexture(GL_TEXTURE0+sort);
    glBindTexture(GL_TEXTURE_CUBE_MAP, texture_id_);
}