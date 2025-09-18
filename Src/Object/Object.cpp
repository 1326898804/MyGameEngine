//
// Created by Konodoki on 2025/8/11.
//

#include "Object.h"

#include <utility>
void Object::OnRender(Camera *camera) {}
void Object::SetBeforeRender(std::function<void()> func) {
    before_render=std::move(func);
}
void Object::SetAfterRender(std::function<void()> func) {
    after_render=std::move(func);
}
