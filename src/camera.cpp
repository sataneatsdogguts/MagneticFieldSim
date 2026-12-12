#include "camera.h"
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/matrix_transform.hpp>

Camera::Camera(float p, float y, float d, float r, glm::vec3 target, float aspectRatio){
    yaw = y;// угол между Х и проекцией вектора на ХY
    pitch = p;//угол между проекцией на XY и вектором
    distance = d;
    rotationSpeed = r;
    cameraTarget = target;
    updateProjection(aspectRatio);
};
glm::mat4 Camera::getViewMatrix(){
    float cx = distance * cos(glm::radians(yaw))*cos(glm::radians(pitch));
    float cy = distance * sin(glm::radians(yaw))*cos(glm::radians(pitch));
    float cz = distance * sin(glm::radians(pitch));
    glm::vec3 cameraPos = glm::vec3(cx, cy, cz);  
    return glm::lookAt(cameraPos, cameraTarget, glm::vec3(0.0f, 0.0f, 1.0f));
};
void Camera::updateProjection(float aspectRatio){
    projection = glm::perspective(glm::radians(45.0f), aspectRatio, 0.1f, 100.0f);
};
void Camera::setPitch(float deltaTime){
    float cur_pitch = pitch + rotationSpeed*deltaTime;
    if (cur_pitch > -89.0 && cur_pitch < 89.0) pitch += rotationSpeed*deltaTime;
}
void Camera::setYaw(float deltaTime){
    yaw += rotationSpeed*deltaTime;
}
glm::mat4 Camera::getViewMatrixProj(){
    glm::mat4 view;
    view = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, -distance));
    view = glm::rotate(view, glm::radians(-90.0f), glm::vec3(0.0f, 0.0f, 1.0f));
    return view;
}
 
glm::mat4 Camera::getProjectionXY(float size, float aspectRatio){
    return glm::mat4(
            1.0f, 0.0f, 0.0f, 0.0f,
            0.0f, 1.0f*aspectRatio, 0.0f, 0.0f,
            0.0f, 0.0f, 0.0f, 0.0f,
            0.0f, 0.0f, 0.0f, 1.0f
            );
}
glm::mat4 Camera::getProjectionXZ(float size, float aspectRatio){
    return glm::mat4(
            1.0f, 0.0f, 0.0f, 0.0f,
            0.0f, 0.0f, 0.0f, 0.0f,
            0.0f, 0.0f, 1.0f, 0.0f,
            0.0f, 0.0f, 0.0f, 1.0f
            );
}
glm::mat4 Camera::getProjectionYZ(float size, float aspectRatio){
    return glm::mat4(
            0.0f, 0.0f, 1.0f, 0.0f,
            0.0f, 1.0f*aspectRatio, 0.0f, 0.0f,
            0.0f, 0.0f, 0.0f, 0.0f,
            0.0f, 0.0f, 0.0f, 1.0f
            );
}

