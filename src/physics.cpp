#include "physics.h"
#include <glm/ext/matrix_float2x3.hpp>
#include <glm/ext/vector_float3.hpp>
#include <vector>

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
std::vector<Equation> getStates(int turn, double w, Equation st_state){
    double period = (w >= 0) ? 2*Consts::PI/w : -2*Consts::PI/w;
    int steps_per_turn = 200;
    double dt = period/steps_per_turn;
    std::vector<Equation> states;
    Equation cur_state = st_state;
    states.push_back(cur_state);
    for (int i = 0; i< turn*steps_per_turn; i++){
        cur_state = getState_RK4(cur_state, dt, w);
        states.push_back(cur_state);
    }
    return states;
}

