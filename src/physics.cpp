#include "physics.h"
#include <glm/ext/matrix_float2x3.hpp>
#include <glm/ext/vector_float3.hpp>
#include <iostream>

float getPeriod(float w){return 2 * Consts::PI / w;}

double Particle::getW(){
    return magnetic_vector*charge/mass;
}
glm::mat2x3 Particle::getStartState(){
    return glm::mat2x3(start_coord, start_velocity);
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

glm::mat2x3 getState(glm::mat2x3 startMotionEquation, double w){
    glm::vec3 velocity = startMotionEquation[1];
    glm::mat2x3 result(
            velocity.x, velocity.y, velocity.z,
            w*velocity.y, -w*velocity.x, 0
            );
    return result;
}
glm::mat2x3 getState_RK4(glm::mat2x3 startMotionEquation, float t, double w){
    glm::mat2x3 MotionEquation = startMotionEquation;
    int N = 1000;
    float dt = t / N;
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

std::vector<glm::mat2x3> getStates(int steps, int turn_count, float w, glm::vec3 st_velocity, glm::vec3 st_coord){
    int steps_count = steps * turn_count;
    glm::mat2x3 start_state = glm::mat2x3(st_coord, st_velocity);
    std::vector<glm::mat2x3> states;
    states.push_back(start_state);
    float period = 2 * Consts::PI / w;
    float dt = period/steps;
    float t = 0;
    for (int i = 0; i < steps_count; i++) {
        glm::mat2x3 state = glm::mat2x3(
                getCoordAnalytical(t, st_velocity, st_coord, w), 
                getVelocityAnalytical(t, st_velocity, w)
                );
        states.push_back(state);
        t += dt;
     } 
    return states;
}
void printState(glm::mat2x3 state){
    for (int i = 0; i < 2; ++i) {
       for (int j = 0; j < 3; ++j) {
           std::cout << state[i][j] << '\n';
        } 
       std::cout << '\n';
    }
       std::cout << '\n' << '\n';
}

void TestRK4(glm::mat2x3 startState, float t, glm::vec3 st_velocity, glm::vec3 st_coord, float w){
    glm::vec3 velocity = getVelocityAnalytical(t, st_velocity, w);
    glm::vec3 coord = getCoordAnalytical(t, st_velocity, st_coord, w);

    std::cout << coord.x << '\n' << coord.y << '\n' << coord.z << '\n';
    std::cout << velocity.x << '\n' << velocity.y << '\n' << velocity.z << '\n';

    std::cout << '\n';

    glm::mat2x3 res = getState_RK4(startState, t, w);
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 3; j++) {
            std::cout << res [i][j] << '\n';
        }
    }
}
