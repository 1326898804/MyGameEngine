//
// Created by Konodoki on 2025/8/12.
//

#include "ObjCursor.h"
//
// Created by Konodoki on 2025/8/12.
//

#include "ObjSkyBox.h"

#include "EngineWindow/EngineWindow.h"
#include "ObjBlock.h"
unsigned int ObjCursor::VAO=0,ObjCursor::VBO=0;
ObjCursor::~ObjCursor() {}
ObjCursor::ObjCursor()
{
    shader_=ShaderManager::LoadShader("cursor_shader", "Asset/Shader/CursorVertShader.vert", "Asset/Shader/CursorFragShader.frag");
}
void ObjCursor::OnCreate() {
    if (VAO==0&&VBO==0) {
        SDL_Log("注册Cursor顶点缓存");
        static const float cursor_data[]={
            //X
            0.0f,0.0f,0.0f,1.0f,0.0f,0.0f,
            0.1f,0.0f,0.0f,1.0f,0.0f,0.0f,
            //Y
            0.0f,0.0f,0.0f,0.0f,1.0f,0.0f,
            0.0f,0.1f,0.0f,0.0f,1.0f,0.0f,
            //Z
            0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,
            0.0f,0.0f,0.1f,0.0f,0.0f,1.0f,
        };
        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);
        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, 36 * sizeof(float), cursor_data, GL_STATIC_DRAW);
        // 配置顶点属性
        // 位置属性 (location = 0)
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
        // 颜色属性 (location = 1)
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);
        glBindVertexArray(0); // 解绑VAO
    }
}
void ObjCursor::OnRender(Camera *camera) {
    before_render();
    shader_->setMat4("model",model_);
    glBindVertexArray(VAO);
    glDrawArrays(GL_LINES, 0, 6); // 36个顶点（6个面 × 每个面2个三角形 × 每个三角形3个顶点）
    after_render();
}
void ObjCursor::OnDestroy() {
    glDeleteBuffers(1,&VAO);
    glDeleteBuffers(1,&VBO);
}
