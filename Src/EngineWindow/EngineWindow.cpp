//
// Created by Konodoki on 2025/8/10.
//

#include "EngineWindow.h"

#include <algorithm>
#include <iostream>
#include <random>

#include "glm/gtc/matrix_transform.hpp"
std::shared_ptr<EngineWindow> EngineWindow::instance = nullptr;
std::shared_ptr<TextureManager> EngineWindow::texture_ = nullptr;
std::shared_ptr<ShaderManager> EngineWindow::shader_ = nullptr;
EngineWindow::EngineWindow(const std::string& title, const int width, const int height) : camera_(width,height) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL Init Error: %s\n", SDL_GetError());
        std::terminate();
    }
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_ACCELERATED_VISUAL, 1);
    SDL_GL_SetAttribute(SDL_GL_RED_SIZE, 8);
    SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE, 8);
    SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE, 8);
    SDL_GL_SetAttribute(SDL_GL_ALPHA_SIZE, 8);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 2);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    float main_scale = SDL_GetDisplayContentScale(SDL_GetPrimaryDisplay());
    window = SDL_CreateWindow(title.c_str(), width*main_scale, height*main_scale, SDL_WINDOW_OPENGL | SDL_WINDOW_HIGH_PIXEL_DENSITY);
    if (window == nullptr) {
        SDL_Log("SDL Create Window Error: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        std::terminate();
    }
    gl_context = SDL_GL_CreateContext(window);
    SDL_GL_MakeCurrent(window, gl_context);
    gladLoadGL();
    SDL_Log("The Loaded GL version is %d.%d", GLVersion.major, GLVersion.minor);
    gui_=new Gui(main_scale,window,&gl_context);
}
void EngineWindow::Init(const std::string &title, const int width, const int height) {
    if (instance!=nullptr) {
        std::cerr<<"You Can Only Init EngineWindow Once!"<<std::endl;
        std::terminate();
    }
    instance.reset(new EngineWindow(title,width,height));
    ShaderManager::Init();
    shader_=ShaderManager::Instance();
    TextureManager::Init();
    texture_ = TextureManager::Instance();
}
EngineWindow::~EngineWindow() {
    //释放GUI
    gui_->DestroyGui();
    delete gui_;
    //释放SDL窗口
    (void)SDL_GL_DestroyContext(gl_context);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

EngineWindow &EngineWindow::Instance() {
    if (instance==nullptr) {
        throw std::runtime_error("EngineWindow not initialized. Call InitEngineWindow first!");
    }
    return *instance;
}
void EngineWindow::addObject(std::shared_ptr<Object> object) {
    object->OnCreate();
    render_list_.push_back(object);
}
void EngineWindow::addSkybox(std::shared_ptr<Object> object) {
    object->OnCreate();
    sky_box_list_.push_back(object);
}
void EngineWindow::addCursor(std::shared_ptr<Object> object) {
    object->OnCreate();
    cursor_list_.push_back(object);
}
void EngineWindow::ready() {
}
void EngineWindow::run(){
    bool exit_v = false;
    ready();
    const bool *keyState = SDL_GetKeyboardState(NULL);
    Uint64 NOW = SDL_GetPerformanceCounter();
    Uint64 LAST = 0;
    float deltaTime = 0;
    while(!exit_v) {
        LAST = NOW;
        NOW = SDL_GetPerformanceCounter();
        deltaTime = (float)((NOW - LAST) / (float)SDL_GetPerformanceFrequency());
        SDL_Event event;
        while(SDL_PollEvent(&event)) {
            gui_->handleEvent(&event);
            if ((gui_->io->WantCaptureMouse||gui_->io->WantCaptureKeyboard)&&!mouse_captured) {
                continue;
            }
            switch (event.type) {
                case SDL_EVENT_QUIT:
                    exit_v = true;
                    break;
                case SDL_EVENT_MOUSE_WHEEL:
                    if (mouse_captured)
                        camera_.mouse_scroll_event(event.wheel.y);
                    break;
                case SDL_EVENT_MOUSE_MOTION:
                    if (mouse_captured) {
                        SDL_WarpMouseInWindow(window, 0, 0);
                        camera_.processMouseMovement(event.motion.xrel, event.motion.yrel);
                    }
                    break;
                case SDL_EVENT_KEY_DOWN:
                    key_down(deltaTime,event.key.key);
                    break;
                case SDL_EVENT_MOUSE_BUTTON_DOWN:
                    mouse_down(event.button.button);
                default:
                    break;
            }
        }
        key_event(deltaTime,keyState);
        render();
        gui_->render();
        SDL_GL_SwapWindow(window);
        //限制帧数
        float err=gui_->io->Framerate-gui_->target_fps;
        float d_ms=std::clamp(0.3f*err+0.01f*sum_fps_err,-33.0f,100.0f);
        sum_fps_err+=err;
        SDL_Delay(static_cast<unsigned int>(d_ms+33));
    }
}
void EngineWindow::render() {
    if (opengl_draw_fill!=_last_opengl_draw_fill) {
        if (opengl_draw_fill) {
            glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        }else {
            glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        }
    }
    _last_opengl_draw_fill=opengl_draw_fill;
    glClearColor(gui_->clear_color.x,gui_->clear_color.y,gui_->clear_color.z,gui_->clear_color.w);
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    //渲染天空盒
    for (const auto &obj:sky_box_list_) {
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LEQUAL);
        obj->shader_->Use();
        obj->shader_->setMat4("view",glm::mat4(glm::mat3(camera_.getView())));
        obj->shader_->setMat4("projection",camera_.getProjection());
        obj->OnRender(&camera_);
    }
    //渲染其他
    for (const auto &obj:render_list_) {
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS);
        obj->shader_->Use();
        obj->shader_->setMat4("view",camera_.getView());
        obj->shader_->setMat4("projection",camera_.getProjection());
        obj->OnRender(&camera_);
    }
    //渲染坐标系箭头等
    for (const auto &obj:cursor_list_) {
        glDisable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS);
        glm::vec3 pos;
        pos.x = -cos(glm::radians(camera_.yaw)) * cos(glm::radians(camera_.pitch));
        pos.y = -sin(glm::radians(camera_.pitch));
        pos.z = -sin(glm::radians(camera_.yaw)) * cos(glm::radians(camera_.pitch));
        glm::mat4 view=glm::lookAt(pos, glm::vec3(0,0,0), camera_.cameraUp);
        pos*=10;
        obj->shader_->Use();
        obj->shader_->setMat4("view",view);
        obj->shader_->setMat4("projection",camera_.getProjection());
        obj->OnRender(&camera_);
    }
}
void EngineWindow::key_event(float delta_time,const bool *keyState) {
    if (mouse_captured)
        camera_.key_process(delta_time,keyState);
}
void EngineWindow::key_down(float delta_time, const SDL_Keycode key) {
    if (key==SDLK_ESCAPE&&mouse_captured) {
        int w, h;
        SDL_GetWindowSize(window, &w, &h);
        SDL_WarpMouseInWindow(window, static_cast<float>(w)/2.0f, static_cast<float>(h)/2.0f);
        SDL_SetWindowRelativeMouseMode(window,false);
        mouse_captured=false;
    }
}
void EngineWindow::mouse_down(uint8_t btn) {
    if (btn==SDL_BUTTON_LEFT&&!mouse_captured) {
        SDL_SetWindowRelativeMouseMode(window,true);
        mouse_captured=true;
    }
}
