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

using Equation = std::array<double, 6>;
// {
//     vx, vy, vz,
//     x, y, z
// };
Equation getValues(Equation &eq, double w);

Equation getState_RK4(Equation &eq, float t, double w);
std::vector<Equation> getStates(float time, double w, Equation st_state);

