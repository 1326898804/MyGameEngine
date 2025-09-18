//
// Created by Konodoki on 2025/8/11.
//

#ifndef MYGAMEENGINE_OBJECT_H
#define MYGAMEENGINE_OBJECT_H
#include <functional>


#include "EngineWindow/Camera.h"
#include "Shader/Shader.h"
#include "Texture/Texture.h"
#include "glm/gtc/matrix_transform.hpp"
class Object {
public:
    glm::mat4 model_ = glm::mat4(1.0f);
    template<typename T, glm::qualifier Q>
    void scale(glm::vec<3, T, Q> const& v) {
        model_ = glm::scale(model_, v);
    }

    template<typename T, glm::qualifier Q>
    void translate(glm::vec<3, T, Q> const& v) {
        model_ = glm::translate(model_, v);
    }

    template<typename T, glm::qualifier Q>
    void rotate(T angle, glm::vec<3, T, Q> const& v) {
        model_ = glm::rotate(model_, angle, v);
    }
    std::shared_ptr<TextureBase> texture_;
    std::shared_ptr<Shader> shader_;
    std::function<void()> before_render=[](){};
    std::function<void()> after_render=[](){};
    virtual ~Object() = default;
    virtual void OnCreate(){};
    virtual void OnRender(Camera *camera);
    virtual void OnDestroy(){};
    void SetBeforeRender(std::function<void()> func);
    void SetAfterRender(std::function<void()> func);
};
#endif // MYGAMEENGINE_OBJECT_H
