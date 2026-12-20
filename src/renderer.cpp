#include "renderer.h"
#include "shapes.h"

#include <array>
#include <glm/ext/matrix_transform.hpp>


Trace *genTrace(float scale, std::vector<std::array<double, 6>> states){
    std::vector<float> *points = new std::vector<float>;
    for (int i = 0; i < states.size(); i++) {
        points->push_back(states[i][3]*scale);
        points->push_back(states[i][4]*scale);
        points->push_back(states[i][5]*scale);
    };
    Trace *trace = new Trace(points, 1.0f, 1.0f, 1.0f);
    delete points;
    return trace;
}

Renderer::Renderer(std::vector<std::array<double, 6>> st, float scale, float width, float radius):
    sphere(16, 16, radius),
    axes(width),
    axes_program(shader_v, shader_f),
    sphere_program(sphere_shader_v, shader_f)
{
    trace = nullptr;
    UpdateStates(st, scale);
}
Renderer::~Renderer(){
    delete trace;
}

void Renderer::UpdateStates(std::vector<std::array<double, 6>> st, float scale){ //генерация нового следа
    states = st;
    steps_count = states.size()-1;
    current_step = 0;
    delete trace;
    trace = nullptr;
    trace = genTrace(scale, states);
}

void Renderer::Step(glm::mat4 projection, glm::mat4 view, float scale, bool isRunning, int states_per_time){
    axes_program.use();
    axes_program.setUniform("projection", projection);
    axes_program.setUniform("view", view);
    axes.Draw(2);
    trace->Draw(current_step, 1.0f);

    sphere_program.use();
    //передача переменных в шейдер
    sphere_program.setUniform("projection", projection);
    sphere_program.setUniform("view", view);
    //создание матрицы model для изменения положения сферы на основе координат
    glm::mat4 model = glm::translate(glm::mat4(1.0f), glm::vec3(states[current_step][3], states[current_step][4], states[current_step][5])*scale);
    sphere_program.setUniform("model", model);
    sphere.Draw();
    
    if (current_step < steps_count - states_per_time && isRunning) current_step+=states_per_time;
}

