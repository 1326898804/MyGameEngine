//
// Created by Konodoki on 2025/8/10.
//

#ifndef MYGAMEENGINE_WINDOW_H
#define MYGAMEENGINE_WINDOW_H
#include <memory>
#include <vector>

#include "Camera.h"
#include "Gui/gui.h"
#include "Object/ObjModel.h"
#include "Object/Object.h"
#include "SDL3/SDL.h"
#include "Shader/Shader.h"
#include "Texture/Texture.h"
#include "Texture/TextureManager.h"
class EngineWindow {
    static std::shared_ptr<EngineWindow> instance;
    EngineWindow(const std::string& title,int width,int height);
    SDL_GLContext gl_context;
    std::vector<std::shared_ptr<Object>> render_list_;
    std::vector<std::shared_ptr<Object>> sky_box_list_;
    std::vector<std::shared_ptr<Object>> cursor_list_;
    Gui *gui_;
    float sum_fps_err=0;
    bool mouse_captured=false;
    void ready();
    void render();
public:
    Camera camera_;
    SDL_Window *window;
    static std::shared_ptr<TextureManager> texture_;
    static std::shared_ptr<ShaderManager> shader_;
    bool opengl_draw_fill = true;
    bool _last_opengl_draw_fill = true;
    void run();
    ~EngineWindow();
    EngineWindow(const EngineWindow&) = delete;
    EngineWindow& operator=(const EngineWindow&) = delete;
    static void Init(const std::string &title, int width, int height);
    static EngineWindow &Instance();
    void addObject(std::shared_ptr<Object> object);
    void addSkybox(std::shared_ptr<Object> object);
    void addCursor(std::shared_ptr<Object> object);
    void key_event(float delta_time, const bool *keyState);
    void key_down(float delta_time, SDL_Keycode key);
    void mouse_down(uint8_t btn);
};
#endif // MYGAMEENGINE_WINDOW_H
