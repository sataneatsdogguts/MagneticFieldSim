#include <glm/ext/vector_float3.hpp>
#include <glm/trigonometric.hpp>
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
        glm::vec3(100000, 0, 50000), 
        Consts::MAGNETIC_VECTOR*p.charge/p.mass
    };

    glm::vec3 velocity = getVelocityAnalytical(3e-7, p.start_velocity, p.w);
    glm::vec3 coord = getCoordAnalytical(3e-7, p.start_velocity, p.start_coord, p.w);


    std::cout << coord.x << '\n' << coord.y << '\n' << coord.z << '\n';
    std::cout << velocity.x << '\n' << velocity.y << '\n' << velocity.z << '\n';

    return 0;
}
