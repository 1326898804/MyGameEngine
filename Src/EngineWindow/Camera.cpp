//
// Created by Konodoki on 2025/8/11.
//

#include "Camera.h"
#include "SDL3/SDL.h"
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "MyMath/MyMath.h"
void Camera::processMouseMovement(float xoffset, float yoffset, bool constrainPitch) {
    xoffset *= sensitivity;
    yoffset *= sensitivity;

    yaw += xoffset;
    pitch -= yoffset;

    if (constrainPitch) {
        if (pitch > 89.0f)
            pitch = 89.0f;
        if (pitch < -89.0f)
            pitch = -89.0f;
    }
}
glm::mat4 Camera::getView() {
    glm::vec3 front;
    front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    front.y = sin(glm::radians(pitch));
    front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    cameraFront = glm::normalize(front);
    view_ = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
    return view_;
}
glm::mat4 Camera::getProjection() {
    // projection_ = glm::ortho(-2.0f, 2.0f, -2.0f, 2.0f, 0.0f, 100.0f);
    projection_ = glm::perspective(glm::radians(fov), (float) widow_width / (float) window_height, 0.1f, 100.0f);
    return projection_;
}
Camera::Camera(int width, int height) : widow_width(width), window_height(height) {}
void Camera::key_process(float delta_time, const bool *keyState) {
    float m_speed = speed * delta_time * (is_running?5.0f:1.0f);
    float front_behind = (keyState[SDL_SCANCODE_W] ? 1.0f : 0.0f) + (keyState[SDL_SCANCODE_S] ? -1.0f : 0.0f);
    float left_right = (keyState[SDL_SCANCODE_A] ? 1.0f : 0.0f) + (keyState[SDL_SCANCODE_D] ? -1.0f : 0.0f);
    float up_down = (keyState[SDL_SCANCODE_SPACE] ? 1.0f : 0.0f) + (keyState[SDL_SCANCODE_LSHIFT] ? -1.0f : 0.0f);
    cameraPos += m_speed * cameraFront * front_behind;
    cameraPos -= left_right * glm::normalize(glm::cross(cameraFront, cameraUp)) * m_speed;
    cameraPos += m_speed * cameraUp * up_down;
    pitch += ((keyState[SDL_SCANCODE_UP] ? 1.0f : 0.0f) + (keyState[SDL_SCANCODE_DOWN] ? -1.0f : 0.0f)) * m_speed * 10;
    yaw += ((keyState[SDL_SCANCODE_LEFT] ? -1.0f : 0.0f) + (keyState[SDL_SCANCODE_RIGHT] ? 1.0f : 0.0f)) * m_speed * 10;
    yaw = MyMath::cyclic_clamp(yaw,0.0f,360.0f);
    if (keyState[SDL_SCANCODE_LCTRL] && (keyState[SDL_SCANCODE_W]||keyState[SDL_SCANCODE_S]||keyState[SDL_SCANCODE_A]||keyState[SDL_SCANCODE_D])) {
        is_running = true;
    }
    if (!keyState[SDL_SCANCODE_W]&&!keyState[SDL_SCANCODE_S]&&!keyState[SDL_SCANCODE_A]&&!keyState[SDL_SCANCODE_D]) {
        is_running = false;
    }
    static bool last_c;
    if (last_c!=keyState[SDL_SCANCODE_C]) {
        fov=keyState[SDL_SCANCODE_C]?1.0f:45.0f;
    }
    last_c=keyState[SDL_SCANCODE_C];
}
void Camera::mouse_scroll_event(float yoffset) {
    fov -= (float) yoffset;
    if (fov < 1.0f)
        fov = 1.0f;
    if (fov > 45.0f)
        fov = 45.0f;
}
