//
// Created by Konodoki on 2025/8/14.
//

#ifndef MYGAMEENGINE_TEXTUREMODEL_H
#define MYGAMEENGINE_TEXTUREMODEL_H
#include <string>
#include <vector>

#include "Shader/Shader.h"
#include "glad/glad.h"
class TextureModel{
private:
    std::vector<unsigned int> DIFFUSE_texture_id;
    std::vector<unsigned int> NORMALS_texture_id;
    std::vector<unsigned int> SPECULAR_texture_id;
    static unsigned long load_texture_2d_(const std::string &name, const char *img_path);
public:
    ~TextureModel();
    explicit TextureModel(const std::string &name,const std::vector<std::string>& DIFFUSE_files, const std::vector<std::string>& NORMALS_files,
                           const std::vector<std::string>& SPECULAR_files);
    void ActivateTexture(Shader *shader) const;
};
#endif // MYGAMEENGINE_TEXTUREMODEL_H
