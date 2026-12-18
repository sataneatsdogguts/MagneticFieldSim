#include "physics.h"
#include <glm/ext/matrix_float2x3.hpp>
#include <glm/ext/vector_float3.hpp>
#include <vector>
#include <iostream>

Equation getState_RK4(Equation &eq, float dt, double w){
    int N = 6;
    Equation k1 = getValues(eq, w);
    Equation temp;
    // Второй шаг
    for (int i = 0; i < N; i++)
        temp[i] = eq[i] + dt * k1[i] / 2.0;
    Equation k2 = getValues(temp, w);
    // Третий  шаг
    for (int i = 0; i < N; i++)
        temp[i] = eq[i] + dt * k2[i] / 2.0;
    Equation k3 = getValues(temp, w);
    // Четвертый шаг
    for (int i = 0; i < N; i++)
        temp[i] = eq[i] + dt * k3[i];
    Equation k4 = getValues(temp, w);
    // Вычисление нового состояния
    Equation res;
    for (int i = 0; i < N; i++) {
        res[i] = eq[i] + dt / 6.0 * (k1[i] + 2.0 * k2[i] + 2.0 * k3[i] + k4[i]);
    }
    return res;
}

Equation getValues(Equation &eq, double w){
    return{
        w* eq[1],
        -w*eq[0],
        0,
        eq[0],
        eq[1],
        eq[2]
    };
}
std::vector<Equation> getStates(float time, double w, Equation st_state){
    //количество оборотов
    int turn_count = time * std::abs(w) / (2 * Consts::PI);
    std::cout << turn_count << '\n';
    int steps_per_turn = 600;
    int steps_count = std::max(steps_per_turn*10, steps_per_turn*turn_count);
    std::cout << steps_count << '\n';
    double dt = time / steps_count;
    std::vector<Equation> states;
    Equation cur_state = st_state;
    states.push_back(cur_state);
    for (int i = 0; i< steps_count; i++){
        cur_state = getState_RK4(cur_state, dt, w);
        states.push_back(cur_state);
    }
    return states;
}

