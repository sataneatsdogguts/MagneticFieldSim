#include "camera.h"
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/matrix_transform.hpp>

Camera::Camera(float p, float y, float d, float r, glm::vec3 target, float aspectRatio){
    yaw = y;// угол между Х и проекцией вектора на ХY
    pitch = p;//угол между проекцией на XY и вектором
    distance = d;
    rotationSpeed = r;
    cameraTarget = target;
};
glm::mat4 Camera::getViewMatrix(){
    float cx = distance * cos(glm::radians(yaw))*cos(glm::radians(pitch));
    float cy = distance * sin(glm::radians(yaw))*cos(glm::radians(pitch));
    float cz = distance * sin(glm::radians(pitch));
    glm::vec3 cameraPos = glm::vec3(cx, cy, cz);  
    return glm::lookAt(cameraPos, cameraTarget, glm::vec3(0.0f, 0.0f, 1.0f));
};
glm::mat4 Camera::getProjection(float aspectRatio){
    return glm::perspective(glm::radians(45.0f), aspectRatio, 0.1f, 100.0f);
};
void Camera::setPitch(float deltaTime){
    float cur_pitch = pitch + rotationSpeed*deltaTime;
    if (cur_pitch > -89.0 && cur_pitch < 89.0) pitch = cur_pitch;
}
void Camera::setYaw(float deltaTime){
    yaw += rotationSpeed*deltaTime;
}
void Camera::setDistansce(int sign){
    int d = distance + 1 * sign;
    if (d > 0 && d < 10) distance = d;
}
glm::mat4 Camera::getOrtho(float aspectRatio){
    float scale = distance * 0.5f;
    return glm::ortho(-scale*aspectRatio, scale*aspectRatio, -scale, scale, -100.0f, 100.0f);
}
glm::mat4 Camera::getViewXY(){ 
        return glm::lookAt(
                glm::vec3(0.0f, 0.0f, distance),
                cameraTarget,
                glm::vec3(0.0, 1.0f, 0.0f)
        );
    }
glm::mat4 Camera::getViewXZ(){
    return glm::lookAt(
            glm::vec3(0.0f, distance, 0.0f), 
            cameraTarget,
            glm::vec3(0.0f, 0.0f, 1.0f)
        );
}
glm::mat4 Camera::getViewYZ(){
    return glm::lookAt(
            glm::vec3(distance, 0.0f, 0.0f), 
            cameraTarget, 
            glm::vec3(0.0f, 1.0f, 0.0f)
        );
}

