//
// Created by Konodoki on 2025/8/13.
//

#include "ObjModel.h"

#include "EngineWindow/EngineWindow.h"
std::map<std::string,unsigned int> ObjModel::vao_map={};
std::map<std::string,std::shared_ptr<TextureModel>> ObjModel::texture_map={};
std::map<std::string,std::vector<unsigned int>> ObjModel::index_map={};
ObjModel::~ObjModel() {}
ObjModel::ObjModel(const std::string &name):name(name) {
    shader_ = ShaderManager::LoadShader("model_shader", "Asset/Shader/ModelVertShader.vert", "Asset/Shader/ModelFragShader.frag");
    if (vao_map.contains(name)&&texture_map.contains(name)) {
        return;
    }
    index_map[name]=std::vector<unsigned int>();
    std::string path="Asset/Model/"+name+"/"+name+".obj";
    // 加载 OBJ 文件
    Assimp::Importer importer;
    const aiScene *scene = importer.ReadFile(path, aiProcess_Triangulate | aiProcess_FlipUVs);

    if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) {
        SDL_Log("Error loading ObjModel:%s", importer.GetErrorString());
        return;
    }
    SDL_Log("Success for loading ObjModel %s:%s", name.c_str(), path.c_str());
    std::vector<std::string> DIFFUSE_files;
    std::vector<std::string> NORMALS_files;
    std::vector<std::string> SPECULAR_files;
    for (unsigned int i = 0; i < scene->mNumMaterials; i++) {
        aiMaterial *material = scene->mMaterials[i];
        aiString texturePath;
        for (int j = 0; j < 28; j++) {
            const unsigned int count=material->GetTextureCount(static_cast<aiTextureType>(j));
            if (count >0) {
                for (int k=0;k<count;k++) {
                    if (j==aiTextureType_DIFFUSE&&material->GetTexture(aiTextureType_DIFFUSE, k, &texturePath)==AI_SUCCESS) {
                        SDL_Log("%s:漫反射贴图%d: %s", name.c_str(),k, texturePath.C_Str());
                        DIFFUSE_files.emplace_back(texturePath.C_Str());
                    }else
                    if (j==aiTextureType_HEIGHT&&material->GetTexture(aiTextureType_HEIGHT, k, &texturePath)==AI_SUCCESS) {
                        SDL_Log("%s:法线贴图%d: %s", name.c_str(),k, texturePath.C_Str());
                        NORMALS_files.emplace_back(texturePath.C_Str());
                    }else
                    if (j==aiTextureType_SPECULAR&&material->GetTexture(aiTextureType_SPECULAR, k, &texturePath)==AI_SUCCESS) {
                        SDL_Log("%s:高光贴图%d: %s", name.c_str(),k, texturePath.C_Str());
                        SPECULAR_files.emplace_back(texturePath.C_Str());
                    }else {
                        SDL_Log("%s:找到未处理贴图 %d: %s", name.c_str(), j, texturePath.C_Str());
                    }
                }
            }
        }
    }
    std::shared_ptr<TextureModel> texture_ = std::make_shared<TextureModel>(name,DIFFUSE_files,NORMALS_files,SPECULAR_files);
    texture_map[name]=texture_;
    int index_tmp=0;
    processNode(scene->mRootNode, scene, vertices, index_map[name], &index_tmp);
    SDL_Log("%s:加载顶点: %u个,索引: %u个", name.c_str(),static_cast<unsigned int>(vertices.size()),static_cast<unsigned int>(index_map[name].size()));
    //载入opengl
    // 创建 VAO、VBO 和 EBO
    GLuint VAO, VBO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    // 绑定 VAO
    glBindVertexArray(VAO);
    // 上传顶点数据到 VBO
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);

    // 上传索引数据到 EBO
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, index_map[name].size() * sizeof(unsigned int), index_map[name].data(), GL_STATIC_DRAW);

    // 设置顶点属性指针
    // 位置（location = 0）
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8*sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // 法线（location = 1）
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8*sizeof(float), (void*)(3*sizeof(float)));
    glEnableVertexAttribArray(1);

    // UV（location = 2）
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8*sizeof(float), (void*)(6*sizeof(float)));
    glEnableVertexAttribArray(2);

    // 解绑
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
    vao_map[name]=VAO;
    SDL_Log("注册ObjModel顶点缓存,id:%d",VAO);
}
void ObjModel::OnCreate() { Object::OnCreate(); }
void ObjModel::OnRender(Camera *camera) {
    Object::OnRender(camera);
    shader_->setMat4("model",model_);
    shader_->setVec3("viewPos",camera->cameraPos.x,camera->cameraPos.y,camera->cameraPos.z);
    shader_->setVec3("light.position", -1367.0f, 1597.0f, -2367.0f); // 保持原有光源位置
    shader_->setVec3("light.ambient",  1.0f, 1.0f, 1.0f);  // 环境光：增加蓝绿色调（水汽影响）
    shader_->setVec3("light.diffuse",  1.0f, 1.0f, 1.0f);   // 漫反射：提升亮度并带淡蓝色（水面反光影响）
    shader_->setVec3("light.specular", 10.0f, 10.0f, 10.0f);   // 镜面光：轻微蓝调（盐雾高光）
    texture_map[name]->ActivateTexture(shader_.get());
    glBindVertexArray(vao_map[name]);
    glDrawElements(GL_TRIANGLES, index_map[name].size(), GL_UNSIGNED_INT, 0);
    // glDrawArrays(GL_TRIANGLES,0,vertices.size());
}
void ObjModel::OnDestroy() { Object::OnDestroy();}
void ObjModel::processNode(aiNode *node, const aiScene *scene,std::vector<Vertex> &vertices,std::vector<unsigned int> &index,int *index_cnt) {
    // SDL_Log("%s : %d meshes",node->mName.C_Str(),node->mNumMeshes);
    // 处理节点所有的网格（如果有的话）
    for(unsigned int i = 0; i < node->mNumMeshes; i++)
    {
        aiMesh *mesh = scene->mMeshes[node->mMeshes[i]];
        // SDL_Log("第%d个mesh：%d个顶点,%d个面",i,mesh->mNumVertices,mesh->mNumFaces);
        for (unsigned int i = 0; i < mesh->mNumVertices; i++) {
            Vertex vertex;
            vertex.position = glm::vec3(mesh->mVertices[i].x, mesh->mVertices[i].y, mesh->mVertices[i].z);

            if (mesh->HasNormals()) {
                vertex.normal = glm::vec3(mesh->mNormals[i].x, mesh->mNormals[i].y, mesh->mNormals[i].z);
            }

            if (mesh->HasTextureCoords(0)) {
                vertex.texCoords = glm::vec2(mesh->mTextureCoords[0][i].x, mesh->mTextureCoords[0][i].y);
            }

            vertices.push_back(vertex);
        }
        // 提取索引数据
        for (unsigned int i = 0; i < mesh->mNumFaces; i++) {
            aiFace face = mesh->mFaces[i];
            for (unsigned int j = 0; j < face.mNumIndices; j++) {
                index.push_back(face.mIndices[j]+(*index_cnt));
            }
        }
        *index_cnt += mesh->mNumVertices;
    }
    // 接下来对它的子节点重复这一过程
    for(unsigned int i = 0; i < node->mNumChildren; i++)
    {
        processNode(node->mChildren[i], scene, vertices, index, index_cnt);
    }
}
