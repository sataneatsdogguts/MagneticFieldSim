#include "math.h"

glm::vec3 getVelocityAnalytical(double time, glm::vec3 startVelocity, double w){
    glm::vec3 velocity;
    double angle = w*time;
    velocity.x = startVelocity.x*glm::cos(angle) + startVelocity.y*glm::sin(angle);
    velocity.y = startVelocity.y*glm::cos(angle) - startVelocity.x*glm::sin(angle);
    velocity.z = startVelocity.z;
    return velocity;
}
glm::vec3 getCoordAnalytical(double time, glm::vec3 startVelocity, glm::vec3 startCoord, double w){
    glm::vec3 coord;
    double angle = w*time;
    coord.x = startCoord.x + (startVelocity.x*sin(angle) + startVelocity.y*(1 - glm::cos(angle))) / w;
    coord.y = startCoord.y + (startVelocity.y*sin(angle) - startVelocity.x*(1 - glm::cos(angle))) / w;
    coord.z = startCoord.z + startVelocity.z*time;
    return coord;
}

glm::mat2x3 getState(glm::mat2x3 startMotionEquation, double w){
    glm::vec3 velocity = startMotionEquation[1];
    glm::mat2x3 result(
            velocity.x, velocity.y, velocity.z,
            w*velocity.y, -w*velocity.x, 0
            );
    return result;
}
glm::mat2x3 getState_RK4(glm::mat2x3 startMotionEquation, int N, double t0, double t_end, double w){
    glm::mat2x3 MotionEquation = startMotionEquation;
    float dt = (t_end - t0) / N;
    glm::mat2x3 k1, k2, k3, k4;
    for (int i = 0; i < N; i++) {
        k1 = getState(MotionEquation, w);
        k2 = getState(MotionEquation + dt/2 * k1, w);
        k3 = getState(MotionEquation + dt/2 * k2, w);
        k4 = getState(MotionEquation + dt * k3, w);
        MotionEquation = MotionEquation + dt/6 * (k1 + 2.0f*k2 + 2.0f*k3 + k4);
     } 
    return MotionEquation;
}


