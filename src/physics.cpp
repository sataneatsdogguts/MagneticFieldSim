#include "physics.h"

#include <cmath>
#include <iostream>

Equation getValues(
    const Equation& eq,
    double q_m,
    double gradient,
    glm::vec3 magnetic,
    MagneticFieldType type
){
    double bx, by, bz;
    if (type == MagneticFieldType::Const) {
        bx = magnetic.x;
        by = magnetic.y;
        bz = magnetic.z;
        return {
            q_m * (by*eq[2] - bz*eq[1]), // vx' = q/m*(By*vz - Bz*vy)
            q_m * (bz*eq[0] - bx*eq[2]), // vy' = q/m*(Bz*vx - Bx*vz) 
            q_m * (bx*eq[1] - by*eq[0]), // vz' = q/m*(Bx*vy - By*vx)
            eq[0], // x' = vx
            eq[1], // y' = vy
            eq[2]  // z' = vz
        };
    }
    // гиперболическое поле B = (gradient * y, gradient * x, 0)
    std::cout << std::sqrt(pow(eq[0], 2)+pow(eq[1], 2) + pow(eq[2], 2)) << '\n';
    return {
        -q_m * gradient * eq[2] * eq[3], //-q/m * g * vz * x
        q_m * gradient * eq[2] * eq[4], // q/m * g * vz * y
        q_m * gradient * (eq[3] * eq[0] - eq[4] * eq[1]), // q/m * g * (x*vy - y*vx)
        eq[0],
        eq[1],
        eq[2]
    };
}
    
Equation getState_RK4(
    const Equation& eq,
    double dt,
    double q_m,
    double gradient,
    glm::vec3 magnetic,
    MagneticFieldType type
){
    int N = 6;
    //первый шаг
    Equation k1 = getValues(eq, q_m, gradient, magnetic, type);
    Equation temp;
    // второй шаг
    for (int i = 0; i < N; i++)
        temp[i] = eq[i] + dt * k1[i] / 2.0;
    Equation k2 = getValues(temp, q_m, gradient, magnetic, type);
    // третий шаг
    for (int i = 0; i < N; i++)
        temp[i] = eq[i] + dt * k2[i] / 2.0;
    Equation k3 = getValues(temp, q_m, gradient, magnetic, type);
    // четвертый шаг
    for (int i = 0; i < N; i++)
        temp[i] = eq[i] + dt * k3[i];
    Equation k4 = getValues(temp, q_m, gradient, magnetic, type);
   
    // вычисление нового состояния
    Equation res;
    for (int i = 0; i < N; i++) {
        res[i] = eq[i] + dt / 6.0 *
            (k1[i] + 2.0 * k2[i] + 2.0 * k3[i] + k4[i]);
    }
    return res;
}


std::vector<Equation> getStates(
    double time,
    double q_m,
    double gradient,
    const Equation& st_state,
    glm::vec3 magnetic,
    MagneticFieldType type
) {
    if (time <= 0.0) return {st_state};
    int steps_per_turn = 600;
    int steps_count;
    if (type == MagneticFieldType::Const) {
        //  количество оборотов для однородного поля можно
        double w = std::abs(q_m) * sqrt(pow(magnetic[0],2) + pow(magnetic[1],2) + pow(magnetic[2], 2));
        int turn_count = time * w / (2.0 * Consts::PI); //кол-во оборотов
        steps_count = std::max(steps_per_turn * 10, steps_per_turn * turn_count);
    }
    else steps_count = steps_per_turn * 10; // период гиперболического поля

    // std::cout << "Steps: " << steps_count << '\n';
    double dt = time / steps_count;
    std::vector<Equation> states;
    Equation cur_state = st_state;
    states.push_back(cur_state);

    for (int i = 0; i < steps_count; i++) {
        cur_state = getState_RK4(
            cur_state,
            dt,
            q_m,
            gradient,
            magnetic,
            type
        );
        states.push_back(cur_state);
    }

    return states;
}
