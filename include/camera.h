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
    glm::mat4 getProjection(){return projection;}
    glm::mat4 getProjectionXY(float size, float aspectRatio);
    glm::mat4 getProjectionXZ(float size, float aspectRatio);
    glm::mat4 getProjectionYZ(float size, float aspectRatio);
    glm::mat4 getViewMatrixProj();
    void updateProjection(float aspectRatio);
    void setPitch(float deltaTime);
    void setYaw(float deltaTime);
};
