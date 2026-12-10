#include "camera.h"
#include <glm/trigonometric.hpp>
#include <glm/gtc/matrix_transform.hpp>

Camera::Camera(float p, float y, float d, float r, glm::vec3 target, float aspectRatio){
    yaw = y;
    pitch = p;
    distance = d;
    rotationSpeed = r;
    cameraTarget = target;
    updateProjection(aspectRatio);
};
glm::mat4 Camera::getViewMatrix(){
    float cx = distance * cos(glm::radians(pitch))*sin(glm::radians(yaw));
    float cy = distance * sin(glm::radians(pitch));
    float cz = distance * cos(glm::radians(pitch))*cos(glm::radians(yaw));
    glm::vec3 cameraPos = glm::vec3(cx, cy, cz);  
    return glm::lookAt(cameraPos, cameraTarget, glm::vec3(0.0f, 1.0f, 0.0f));
};
void Camera::updateProjection(float aspectRatio){
    projection = glm::perspective(glm::radians(45.0f), aspectRatio, 0.1f, 100.0f);
};
void Camera::setPitch(float deltaTime){
    float cur_pitch = pitch + rotationSpeed*deltaTime;
    if (cur_pitch >= -90 && cur_pitch <= 90) pitch += rotationSpeed*deltaTime;
}
void Camera::setYaw(float deltaTime){
    yaw += rotationSpeed*deltaTime;
}
 
