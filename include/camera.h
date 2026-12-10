#pragma once
#include <glm/ext/matrix_float4x4.hpp>

class Camera{
    float pitch;
    float yaw;
    float distance;
    float rotationSpeed;
    glm::mat4 projection;
    glm::vec3 cameraTarget;

    public:
    Camera(float p, float y, float d, float r, glm::vec3 t, float aspectRatio);
    glm::mat4 getViewMatrix();
    void updateProjection(float aspectRatio);
    glm::mat4 getProjection(){return projection;}
    void setPitch(float deltaTime);
    void setYaw(float deltaTime);
    float getPitch(){return pitch;}
};
