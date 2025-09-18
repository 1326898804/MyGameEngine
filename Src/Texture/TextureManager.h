//
// Created by Konodoki on 2025/8/11.
//

#ifndef MYGAMEENGINE_TEXTUREMANAGER_H
#define MYGAMEENGINE_TEXTUREMANAGER_H
#include <map>
#include <memory>

#include "SDL3/SDL_log.h"
#include "Texture.h"
class TextureManager {
    static std::shared_ptr<TextureManager> instance;
    TextureManager();
    std::map<std::string,std::shared_ptr<TextureBase>> texture_map;
public:
    static void Init();
    static std::shared_ptr<TextureManager> Instance();
    template<typename TextureClass,typename...Args>
    std::shared_ptr<TextureBase> LoadTexture(const std::string &name, Args&&... args);
};
template<typename TextureClass, typename... Args>
std::shared_ptr<TextureBase> TextureManager::LoadTexture(const std::string &name, Args&&... args) {
    static_assert(std::is_base_of_v<TextureBase,TextureClass>, "TextureClass must be derived from TextureBase");
    if (texture_map.contains(name)) {
        return texture_map[name];
    }
    std::shared_ptr<TextureClass> texture=std::make_shared<TextureClass>(std::forward<Args>(args)...);
    std::shared_ptr<TextureBase> base_ptr=std::dynamic_pointer_cast<TextureBase>(texture);
    texture_map[name]=base_ptr;
    SDL_Log("加载纹理成功,%s:%s,id:%d",name.c_str(),base_ptr->class_name.c_str(),base_ptr->texture_id_);
    return base_ptr;
}
#endif // MYGAMEENGINE_TEXTUREMANAGER_H
