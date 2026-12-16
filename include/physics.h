#pragma once
#include <array>
#include <glm/ext/matrix_float2x3.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/vec3.hpp>
#include <glm/mat2x3.hpp>
#include <glm/trigonometric.hpp>
#include <vector>

namespace Consts {
    constexpr double ELECTRON_CHARGE = 1.602e-19;
    constexpr double PROTON_MASS = 1.673e-27;
    constexpr double MAGNETIC_VECTOR = 1.0e-3;
    constexpr double PI = 3.1415926535;
    constexpr float TIME_SCALE = 30.0f;//масштаб времени
    constexpr float SPACE_SCALE = 0.05f; //масштаб пространства
}

// struct Particle{
//     double charge;
//     double mass;
//     double magnetic_vector;
//     glm::vec3 start_coord;
//     glm::vec3 start_velocity;
//
//     double getW();
//     glm::mat2x3 getStartState();
// };

using Equation = std::array<double, 6>;
// {
//     vx, vy, vz,
//     x, y, z
// };
Equation getValues(Equation &eq, double w);

glm::vec3 getVelocityAnalytical(double time, glm::vec3 startVelocity, double w);
glm::vec3 getCoordAnalytical(double time, glm::vec3 startVelocity, glm::vec3 startCoord, double w);

glm::mat2x3 getState(glm::mat2x3 startMotionEquation, double w);
Equation getState_RK4(Equation &eq, float t, double w);
std::vector<Equation> getStates(int steps, double w, Equation st_state);

float getPeriod(float w);
std::vector<glm::mat2x3> getStates(int steps, int turn_count, float w, glm::vec3 st_velocity, glm::vec3 st_coord);
void printState(glm::mat2x3 state);

void TestRK4(glm::mat2x3 startState, float t, glm::vec3 st_velocity, glm::vec3 st_coord, float w);
