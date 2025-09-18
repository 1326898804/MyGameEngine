//
// Created by Konodoki on 2025/8/11.
//

#ifndef MYGAMEENGINE_OBJTRIANGLE_H
#define MYGAMEENGINE_OBJTRIANGLE_H
#include <memory>
#include <vector>


#include "Object.h"
#include "Texture/Texture.h"
#include "glm/glm.hpp"
class ObjBlock final : public Object {
public:
    ~ObjBlock() override;
private:
    static unsigned int VAO,VBO;
public:
    static std::vector<float> generateCubeVertices(glm::vec3 pos, glm::vec3 size);
    explicit ObjBlock(std::shared_ptr<TextureBase> texture);
    void OnCreate() override;
    void OnRender(Camera *camera) override;
    void OnDestroy() override;
};
#endif // MYGAMEENGINE_OBJTRIANGLE_H
