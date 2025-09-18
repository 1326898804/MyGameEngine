//
// Created by Konodoki on 2025/8/11.
//

#include "TextureManager.h"

#include "SDL3/SDL_log.h"
#include "glad/glad.h"
#include "stb_image.h"
std::shared_ptr<TextureManager> TextureManager::instance=nullptr;
TextureManager::TextureManager() = default;
void TextureManager::Init() {
    instance.reset(new TextureManager());
}
std::shared_ptr<TextureManager> TextureManager::Instance() {
    return instance;
}
