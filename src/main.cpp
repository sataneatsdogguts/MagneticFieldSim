#include <glm/ext/matrix_float2x3.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/trigonometric.hpp>
#include <glm/mat2x3.hpp>
#include <iostream>

namespace Consts {
    constexpr double ELECTRON_CHARGE = 1.602e-19;
    constexpr double PROTON_MASS = 1.673e-27;
    constexpr double MAGNETIC_VECTOR = 1.0e-3;
}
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

glm::mat2x3 getStation(glm::mat2x3 startMotionEquation, double w){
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
        k1 = getStation(MotionEquation, w);
        k2 = getStation(MotionEquation + dt/2 * k1, w);
        k3 = getStation(MotionEquation + dt/2 * k2, w);
        k4 = getStation(MotionEquation + dt * k3, w);
        MotionEquation = MotionEquation + dt/6 * (k1 + 2.0f*k2 + 2.0f*k3 + k4);
     } 
    return MotionEquation;
}
struct Particle{
    double charge;
    double mass;
    glm::vec3 start_coord;
    glm::vec3 start_velocity;
    double w;
};

int main() {
    std::cout << "hello world!" << '\n';

    Particle p {
        Consts::ELECTRON_CHARGE, 
        Consts::PROTON_MASS, 
        glm::vec3(0,0,0), 
        glm::vec3(100000.0f, 0.0f, 50000.0f), 
        Consts::MAGNETIC_VECTOR*p.charge/p.mass
    };

    glm::vec3 velocity = getVelocityAnalytical(3e-7, p.start_velocity, p.w);
    glm::vec3 coord = getCoordAnalytical(3e-7, p.start_velocity, p.start_coord, p.w);

    std::cout << coord.x << '\n' << coord.y << '\n' << coord.z << '\n';
    std::cout << velocity.x << '\n' << velocity.y << '\n' << velocity.z << '\n';

    std::cout << '\n';

    glm::mat2x3 startState(p.start_coord, p.start_velocity);

    glm::mat2x3 res = getState_RK4(startState, 10000, 0, 3e-7, p.w);
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 3; j++) {
            std::cout << res [i][j] << '\n';
        }
    }

    return 0;
}
