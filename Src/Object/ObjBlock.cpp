//
// Created by Konodoki on 2025/8/11.
//

#include "ObjBlock.h"
#include <utility>

#include "EngineWindow/EngineWindow.h"
#include "glm/gtc/matrix_transform.hpp"
unsigned int ObjBlock::VAO=0,ObjBlock::VBO=0;
struct Vertex {
    glm::vec3 position;
    glm::vec3 color;
    glm::vec2 texCoord;
};

ObjBlock::~ObjBlock() {
    this->OnDestroy();
}
std::vector<float> ObjBlock::generateCubeVertices(glm::vec3 pos, glm::vec3 size) {
    // 立方体半尺寸
    glm::vec3 halfSize = size * 0.5f;

    // 定义立方体6个面的顶点数据（局部坐标）
    const std::vector<Vertex> cubeVertices = {
        // 前面
        {{-halfSize.x, -halfSize.y,  halfSize.z}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},
        {{ halfSize.x, -halfSize.y,  halfSize.z}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}},
        {{ halfSize.x,  halfSize.y,  halfSize.z}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},
        {{-halfSize.x,  halfSize.y,  halfSize.z}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},

        // 后面
        {{-halfSize.x, -halfSize.y, -halfSize.z}, {0.0f, 0.0f, -1.0f}, {1.0f, 0.0f}},
        {{ halfSize.x, -halfSize.y, -halfSize.z}, {0.0f, 0.0f, -1.0f}, {0.0f, 0.0f}},
        {{ halfSize.x,  halfSize.y, -halfSize.z}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f}},
        {{-halfSize.x,  halfSize.y, -halfSize.z}, {0.0f, 0.0f, -1.0f}, {1.0f, 1.0f}},

        // 左面
        {{-halfSize.x, -halfSize.y, -halfSize.z}, {-1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{-halfSize.x, -halfSize.y,  halfSize.z}, {-1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},
        {{-halfSize.x,  halfSize.y,  halfSize.z}, {-1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}},
        {{-halfSize.x,  halfSize.y, -halfSize.z}, {-1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}},

        // 右面
        {{ halfSize.x, -halfSize.y,  halfSize.z}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{ halfSize.x, -halfSize.y, -halfSize.z}, {1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},
        {{ halfSize.x,  halfSize.y, -halfSize.z}, {1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}},
        {{ halfSize.x,  halfSize.y,  halfSize.z}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}},

        // 底面
        {{-halfSize.x, -halfSize.y, -halfSize.z}, {0.0f, -1.0f, 0.0f}, {0.0f, 1.0f}},
        {{ halfSize.x, -halfSize.y, -halfSize.z}, {0.0f, -1.0f, 0.0f}, {1.0f, 1.0f}},
        {{ halfSize.x, -halfSize.y,  halfSize.z}, {0.0f, -1.0f, 0.0f}, {1.0f, 0.0f}},
        {{-halfSize.x, -halfSize.y,  halfSize.z}, {0.0f, -1.0f, 0.0f}, {0.0f, 0.0f}},

        // 顶面
        {{-halfSize.x,  halfSize.y,  halfSize.z}, {0.0f, 1.0f, 0.0f}, {0.0f, 1.0f}},
        {{ halfSize.x,  halfSize.y,  halfSize.z}, {0.0f, 1.0f, 0.0f}, {1.0f, 1.0f}},
        {{ halfSize.x,  halfSize.y, -halfSize.z}, {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f}},
        {{-halfSize.x,  halfSize.y, -halfSize.z}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f}}
    };

    // 定义面的绘制顺序（每个面2个三角形）
    const std::vector<unsigned int> indices = {
        0, 1, 2,  2, 3, 0,    // 前面
        4, 5, 6,  6, 7, 4,    // 后面
        8, 9, 10, 10,11,8,    // 左面
        12,13,14, 14,15,12,   // 右面
        16,17,18, 18,19,16,   // 底面
        20,21,22, 22,23,20    // 顶面
    };

    // 生成最终的顶点数组（按索引顺序展开）
    std::vector<float> vertices;
    for (unsigned int idx : indices) {
        const Vertex& v = cubeVertices[idx];
        // 应用位置偏移（pos）
        vertices.push_back(v.position.x + pos.x);
        vertices.push_back(v.position.y + pos.y);
        vertices.push_back(v.position.z + pos.z);
        // 颜色
        vertices.push_back(v.color.r);
        vertices.push_back(v.color.g);
        vertices.push_back(v.color.b);
        // 纹理坐标
        vertices.push_back(v.texCoord.s);
        vertices.push_back(v.texCoord.t);
    }

    return vertices;
}
ObjBlock::ObjBlock(std::shared_ptr<TextureBase> texture)
{
    texture_=texture;
    shader_=ShaderManager::LoadShader("block_shader", "Asset/Shader/BlockVertShader.vert", "Asset/Shader/BlockFragShader.frag");
}
void ObjBlock::OnCreate() {
    if (VAO==0&&VBO==0) {
        std::vector<float> vertices = generateCubeVertices(glm::vec3(0,0,0), glm::vec3(1.0f));
        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);
        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
        SDL_Log("注册ObjBlock顶点缓存,id:%d", VAO);
        // 配置顶点属性
        // 位置属性 (location = 0)
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
        // 颜色属性 (location = 1)
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);
        // 纹理坐标属性 (location = 2)
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
        glEnableVertexAttribArray(2);
        glBindVertexArray(0); // 解绑VAO
    }
}
void ObjBlock::OnRender(Camera *camera) {
    before_render();
    shader_->setMat4("model",model_);
    // ==================== 光源参数 ====================
    shader_->setVec3("light.position", -1367.0f, 1597.0f, -2367.0f); // 保持原有光源位置

    // 海洋环境光照调整（湿润空气增强散射）
    shader_->setVec3("light.ambient",  1.0f, 1.0f, 1.0f);  // 环境光：增加蓝绿色调（水汽影响）
    shader_->setVec3("light.diffuse",  1.0f, 1.0f, 1.0f);   // 漫反射：提升亮度并带淡蓝色（水面反光影响）
    shader_->setVec3("light.specular", 1.0f, 1.0f, 1.0f);   // 镜面光：轻微蓝调（盐雾高光）

    // ==================== 草方块材质参数 ====================
    shader_->setVec3("material.ambient",  0.4f, 0.4f, 0.4f);    // 基础草绿色（湿润状态变深）
    shader_->setVec3("material.diffuse", 0.8f,0.8f,0.8f);
    shader_->setVec3("material.specular", 1.0f, 1.0f, 1.0f);    // 镜面：带蓝绿调的湿润反光
    shader_->setFloat("material.shininess", 32.0f);             // 提高反光锐度（模拟水膜）
    shader_->setInt("texture1",0);
    shader_->setVec3("viewPos",camera->cameraPos.x,camera->cameraPos.y,camera->cameraPos.z);
    texture_->ActivateTexture(0);
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, 36); // 36个顶点（6个面 × 每个面2个三角形 × 每个三角形3个顶点）
    after_render();
}
void ObjBlock::OnDestroy() {
    glDeleteBuffers(1,&VAO);
    glDeleteBuffers(1,&VBO);
}
