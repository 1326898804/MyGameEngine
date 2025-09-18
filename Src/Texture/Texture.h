//
// Created by Konodoki on 2025/8/10.
//

#ifndef MYGAMEENGINE_TEXTURE_H
#define MYGAMEENGINE_TEXTURE_H
#include <map>
#include <string>
#include <vector>

#include "Shader/Shader.h"
#include "glad/glad.h"
//这个类只管理glgenTexture生成的对象
class TextureBase {
public:
    virtual ~TextureBase();
    std::string class_name;
    unsigned int texture_id_{};
    virtual void ActivateTexture(size_t sort);
};

class Texture2D : public TextureBase{
public:
    ~Texture2D() override = default;//TextureBase中已经释放
    explicit Texture2D(const std::string &file);
    void ActivateTexture(size_t sort) override;
};
class TextureCube : public TextureBase{
public:
    ~TextureCube() override = default;//TextureBase中已经释放
    explicit TextureCube(std::vector<const char *> files);
    void ActivateTexture(size_t sort) override;
};
#endif // MYGAMEENGINE_TEXTURE_H
