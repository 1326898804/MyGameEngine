//
// Created by Konodoki on 2025/8/13.
//

#ifndef MYGAMEENGINE_OBJMODEL_H
#define MYGAMEENGINE_OBJMODEL_H
#include "Object.h"
#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>

#include "Texture/TextureModel.h"
class ObjModel : public Object {
private:
    struct Vertex {
        glm::vec3 position;
        glm::vec3 normal;
        glm::vec2 texCoords;
    };
    static std::map<std::string,unsigned int> vao_map;
    static std::map<std::string,std::shared_ptr<TextureModel>> texture_map;
    static std::map<std::string,std::vector<unsigned int>> index_map;
    std::string name;
    std::vector<Vertex> vertices;
public:
    ~ObjModel() override;
    explicit ObjModel(const std::string &name);
    void OnCreate() override;
    void OnRender(Camera *camera) override;
    void OnDestroy() override;
    static void processNode(aiNode *node, const aiScene *scene, std::vector<Vertex> &vertices,
                            std::vector<unsigned int> &index, int *index_cnt);
};
#endif // MYGAMEENGINE_OBJMODEL_H
