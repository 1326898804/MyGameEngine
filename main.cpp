#include <EngineWindow/EngineWindow.h>
#include <fstream>
#include <random>
#include "Object/ObjBlock.h"
#include "Object/ObjCursor.h"
#include "Object/ObjModel.h"
#include "Object/ObjSkyBox.h"
#include "Object/Object.h"
#include "glm/gtc/matrix_transform.hpp"
// 随机数生成器初始化
std::random_device rd;
std::mt19937 gen(rd());

// 生成随机float [min, max]
float randomFloat(float min, float max) {
    std::uniform_real_distribution<float> dist(min, max);
    return dist(gen);
}

// 生成随机vec3
glm::vec3 randomVec3(float min, float max) {
    return glm::vec3(randomFloat(min, max), randomFloat(min, max), randomFloat(min, max));
}
void generateRandomBlocks(int count, std::shared_ptr<TextureBase> base) {
    for (int i = 0; i < count; ++i) {
        // 创建block并转换为Object指针
        auto block = std::dynamic_pointer_cast<Object>(std::make_shared<ObjBlock>(base));

        // 随机变换参数
        float scale = randomFloat(0.2f, 1.0f);
        glm::vec3 position = randomVec3(-15.0f, 15.0f);
        float rotationAngle = randomFloat(0.0f, 360.0f);
        glm::vec3 rotationAxis = glm::normalize(randomVec3(-1.0f, 1.0f));

        // 应用随机变换
        // block->scale(glm::vec3(scale));
        // block->translate(position);
        block->translate(glm::vec3(i/10,0,i%10));
        // block->rotate(glm::radians(rotationAngle), rotationAxis);
        // 添加到引擎
        EngineWindow::Instance().addObject(block);
    }
}
int main() {
    EngineWindow::Init("Engine", 1280, 720);
    std::shared_ptr<TextureBase> gress_texture = EngineWindow::texture_->LoadTexture<TextureCube>(
            "block_texture",
            std::vector<const char *>{"Asset/Texture/grass/grass_side.png", "Asset/Texture/grass/grass_side.png", "Asset/Texture/grass/grass_top.png",
                                      "Asset/Texture/grass/grass_bottom.png", "Asset/Texture/grass/grass_side.png", "Asset/Texture/grass/grass_side.png"});
    std::shared_ptr<TextureBase> sky_box_texture = EngineWindow::texture_->LoadTexture<TextureCube>(
            "sky_box_texture",
            std::vector<const char *>{"Asset/Texture/skybox/sky_right.jpg", "Asset/Texture/skybox/sky_left.jpg", "Asset/Texture/skybox/sky_top.jpg",
                                      "Asset/Texture/skybox/sky_bottom.jpg", "Asset/Texture/skybox/sky_front.jpg", "Asset/Texture/skybox/sky_back.jpg"});
    generateRandomBlocks(100, gress_texture);
    auto sky_box = std::dynamic_pointer_cast<Object>(std::make_shared<ObjSkyBox>(sky_box_texture));
    EngineWindow::Instance().addSkybox(sky_box);
    auto cursor = std::dynamic_pointer_cast<Object>(std::make_shared<ObjCursor>());
    for (int i = 0; i < 10; ++i) {
        // 创建block并转换为Object指针
        auto model = std::dynamic_pointer_cast<Object>(std::make_shared<ObjModel>("backpack"));

        // 随机变换参数
        float scale = randomFloat(0.2f, 1.0f);
        glm::vec3 position = randomVec3(-5.0f, 5.0f);
        float rotationAngle = randomFloat(0.0f, 360.0f);
        glm::vec3 rotationAxis = glm::normalize(randomVec3(-1.0f, 1.0f));

        // 应用随机变换
        model->scale(glm::vec3(scale));
        model->translate(position);
        model->rotate(glm::radians(rotationAngle), rotationAxis);
        // 添加到引擎
        EngineWindow::Instance().addObject(model);
    }
    EngineWindow::Instance().addCursor(cursor);
    EngineWindow::Instance().run();
    return 0;
}
