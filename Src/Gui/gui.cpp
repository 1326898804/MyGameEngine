//
// Created by Konodoki on 2025/8/11.
//

#include "gui.h"

#include "EngineWindow/EngineWindow.h"
#include "SDL3/SDL_video.h"
#include "backends/imgui_impl_opengl3.h"
#include "backends/imgui_impl_sdl3.h"
#include "glad/glad.h"
Gui::Gui(int main_scale, SDL_Window *window, SDL_GLContext *gl_context) {
    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    io = &ImGui::GetIO();
    (void) *io;
    io->ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard; // Enable Keyboard Controls
    io->ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad; // Enable Gamepad Controls

    // Setup Dear ImGui style
    ImGui::StyleColorsDark();
    // ImGui::StyleColorsLight();

    // Setup scaling
    ImGuiStyle &style = ImGui::GetStyle();
    style.ScaleAllSizes(main_scale); // Bake a fixed style scale. (until we have a solution for dynamic style scaling,
                                     // changing this requires resetting Style + calling this again)
    style.FontScaleDpi = main_scale; // Set initial font scale. (using io.ConfigDpiScaleFonts=true makes this
                                     // unnecessary. We leave both here for documentation purpose)
    style.FontSizeBase = 35.0f;
    style.WindowRounding=5.0f;
    // io->Fonts->AddFontDefault();
    io->Fonts->AddFontFromFileTTF("Asset\\Font\\MaoKenWangXingYuan-2.ttf", 18.0f);
    // io->Fonts->AddFontFromFileTTF(R"(Asset\\Font\\FiraCode-SemiBold.ttf)",18.0f);
    //  Setup Platform/Renderer backends
    ImGui_ImplSDL3_InitForOpenGL(window, gl_context);
    ImGui_ImplOpenGL3_Init("#version 330");
}
void Gui::DestroyGui() {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();
}
void Gui::handleEvent(SDL_Event *event) { ImGui_ImplSDL3_ProcessEvent(event); }
void Gui::render() {
    int fps_array_size=IM_ARRAYSIZE(fps_arrays);
    for (int i=1;i<fps_array_size;i++) {
        fps_arrays[i-1]=fps_arrays[i];
    }
    fps_arrays[fps_array_size-1]=io->Framerate;
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();
    // 1. Show the big demo window (Most of the sample code is in ImGui::ShowDemoWindow()! You can browse its code to
    // learn more about Dear ImGui!).
    if (show_demo_window)
        ImGui::ShowDemoWindow(&show_demo_window);

    // 2. Show a simple window that we create ourselves. We use a Begin/End pair to create a named window.
    {
        ImGui::Begin("Hello, world!"); // Create a window called "Hello, world!" and append into it.
        ImGui::Text("一些有用的字符串"); // Display some text (you can use a format strings too)
        ImGui::Checkbox("填充模式", &EngineWindow::Instance().opengl_draw_fill);
        ImGui::Checkbox("测试窗口", &show_demo_window); // Edit bools storing our window open/close state
        ImGui::PlotLines("FPS Line",fps_arrays,fps_array_size,0,"",0.0f,120.0f);
        ImGui::SliderFloat("FPS", &target_fps, 30.0f, 120.0f); // Edit 1 float using a slider from 0.0f to 1.0f
        ImGui::ColorEdit3("背景颜色", reinterpret_cast<float *>(&clear_color)); // Edit 3 floats representing a color
        ImGui::Text("平均FPS %.1f",io->Framerate);
        ImGui::Text("坐标 X:%.3f Y:%.3f Z:%.3f",EngineWindow::Instance().camera_.cameraPos.x,EngineWindow::Instance().camera_.cameraPos.y,EngineWindow::Instance().camera_.cameraPos.z);
        ImGui::Text("俯仰角 PITCH:%.3f YAW:%.3f",EngineWindow::Instance().camera_.pitch,EngineWindow::Instance().camera_.yaw);

        ImGui::End();
    }

    // Rendering
    ImGui::Render();
    glViewport(0, 0, (int)io->DisplaySize.x, (int)io->DisplaySize.y);
    // glClearColor(clear_color.x * clear_color.w, clear_color.y * clear_color.w, clear_color.z * clear_color.w,clear_color.w);
    // glClear(GL_COLOR_BUFFER_BIT);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}
