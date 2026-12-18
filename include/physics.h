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
}

using Equation = std::array<double, 6>;
// { 
//     vx, vy, vz,  //структура массива
//     x, y, z
// };

enum class MagneticFieldType {
    Const,       
    Hyperbolic  
};

Equation getValues( //вычисление производных 
    const Equation& eq,
    double q_m,
    double gradient,
    glm::vec3 magnetic,
    MagneticFieldType type
);

Equation getState_RK4(
    const Equation& eq,
    double dt,
    double q_m,
    double gradient,
    glm::vec3 magnetic,
    MagneticFieldType type
);
std::vector<Equation> getStates( //генерация массива состояний
    double time,
    double q_m,
    double gradient,
    const Equation& st_state,
    glm::vec3 magnetic,
    MagneticFieldType type
);
