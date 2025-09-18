//
// Created by Konodoki on 2025/8/12.
//

#ifndef MYGAMEENGINE_OBJCURSOR_H
#define MYGAMEENGINE_OBJCURSOR_H
#include "Object.h"
class ObjCursor final : public Object {
public:
    ~ObjCursor() override;
private:
    static unsigned int VAO,VBO;
public:
    explicit ObjCursor();
    void OnCreate() override;
    void OnRender(Camera *camera) override;
    void OnDestroy() override;
};
#endif // MYGAMEENGINE_OBJCURSOR_H
