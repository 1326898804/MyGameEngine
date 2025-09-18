//
// Created by Konodoki on 2025/8/12.
//

#ifndef MYGAMEENGINE_OBJSKYBOX_H
#define MYGAMEENGINE_OBJSKYBOX_H
#include "Object.h"
class ObjSkyBox final : public Object {
public:
    ~ObjSkyBox() override;
private:
    static unsigned int VAO,VBO;
public:
    explicit ObjSkyBox(std::shared_ptr<TextureBase> texture);
    void OnCreate() override;
    void OnRender(Camera *camera) override;
    void OnDestroy() override;
};
#endif // MYGAMEENGINE_OBJSKYBOX_H
