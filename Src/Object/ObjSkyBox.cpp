//
// Created by Konodoki on 2025/8/12.
//

#include "ObjSkyBox.h"

#include "EngineWindow/EngineWindow.h"
#include "ObjBlock.h"
unsigned int ObjSkyBox::VAO=0,ObjSkyBox::VBO=0;
ObjSkyBox::~ObjSkyBox() {}
ObjSkyBox::ObjSkyBox(std::shared_ptr<TextureBase> texture)
{
    texture_=texture;
    shader_=ShaderManager::LoadShader("sky_box_shader", "Asset/Shader/SkyBoxVertShader.vert", "Asset/Shader/SkyBoxFragShader.frag");
}
void ObjSkyBox::OnCreate() {
    if (VAO==0&&VBO==0) {
        std::vector<float> vertices = ObjBlock::generateCubeVertices(glm::vec3(0,0,0), glm::vec3(1.0f));
        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);
        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
        SDL_Log("注册SkyBox顶点缓存,id:%d", VAO);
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
void ObjSkyBox::OnRender(Camera *camera) {
    before_render();
    shader_->setMat4("model",model_);
    shader_->setInt("texture1",0);
    texture_->ActivateTexture(0);
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, 36); // 36个顶点（6个面 × 每个面2个三角形 × 每个三角形3个顶点）
    after_render();
}
void ObjSkyBox::OnDestroy() {
    glDeleteBuffers(1,&VAO);
    glDeleteBuffers(1,&VBO);
}
