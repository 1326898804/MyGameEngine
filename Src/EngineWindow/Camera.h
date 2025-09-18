//
// Created by Konodoki on 2025/8/11.
//

#ifndef MYGAMEENGINE_CAMERA_H
#define MYGAMEENGINE_CAMERA_H
#include "glm/glm.hpp"
class Camera {
    int widow_width,window_height;
    // 鼠标控制相关变量
    float speed=1.0f;
    float sensitivity = 0.1f; // 鼠标灵敏度
    float fov = 45.0f;
    bool is_running=false;
    glm::mat4 view_=glm::mat4(1.0f);
    glm::mat4 projection_=glm::mat4(1.0f);
public:
    glm::vec3 cameraPos   = glm::vec3(0.0f, 0.0f,  0.0f);
    glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, 1.0f);
    glm::vec3 cameraUp    = glm::vec3(0.0f, 1.0f,  0.0f);
    float pitch=0;
    float yaw=0;
    glm::mat4 getView();
    glm::mat4 getProjection();
    Camera(int width,int height);
    void key_process(float delta_time, const bool *keyState);
    void mouse_scroll_event(float yoffset);
    void processMouseMovement(float xoffset, float yoffset, bool constrainPitch = true);
};
#endif // MYGAMEENGINE_CAMERA_H
