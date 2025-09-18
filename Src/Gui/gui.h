//
// Created by Konodoki on 2025/8/11.
//

#ifndef MYGAMEENGINE_GUI_H
#define MYGAMEENGINE_GUI_H
#include "SDL3/SDL_video.h"
#include "backends/imgui_impl_sdl3.h"
class Gui {
    bool show_demo_window = false;
public:
    ImGuiIO *io;
    float target_fps=60.0f;
    float fps_arrays[100]={0};
    ImVec4 clear_color{0.3f,0.3f,0.3f,0.0f};
    Gui()=delete;
    Gui(int main_scale, SDL_Window *window, SDL_GLContext *gl_context);
    void DestroyGui();
    void handleEvent(SDL_Event *event);
    void render();
};
#endif // MYGAMEENGINE_GUI_H
