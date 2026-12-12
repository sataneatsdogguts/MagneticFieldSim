#include "renderer.h"
#include "shapes.h"

#include <glm/ext/matrix_transform.hpp>


Trace genTrace(float scale, std::vector<glm::mat2x3> states){
    std::vector<float> *points = new std::vector<float>;
    for (int i = 0; i < states.size(); i++) {
        points->push_back(states[i][0][0]*scale);
        points->push_back(states[i][0][1]*scale);
        points->push_back(states[i][0][2]*scale);
    };
    Trace trace(points, 1.0f, 1.0f, 1.0f);
    delete points;
    return trace;
}
Sphere genSphere(float radius){
    return Sphere(16, 16, radius);
}
Axes3D genAxes(float width){
    return Axes3D(width);
}

Renderer::Renderer(std::vector<glm::mat2x3> st, float scale, float width, float radius):
    sphere(16, 16, radius),
    axes(width),
    axes_program(shader_v, shader_f),
    sphere_program(sphere_shader_v, shader_f)
{
    isProjXY = 0;
    isProjXZ = 0;
    isProjYZ = 0;
    isRunning = 0;
    states = st;
    trace = genTrace(scale, st);
    current_step = 0;
    steps_count = states.size()-1;
}

void Renderer::setProjXY(){
    isProjXY = 1;
    isProjXZ = 0;
    isProjYZ = 0;
}
void Renderer::setProjXZ(){
    isProjXZ = 1;
    isProjXY = 0;
    isProjYZ = 0;
}
void Renderer::setProjYZ(){
    isProjYZ = 1;
    isProjXY = 0;
    isProjXZ = 0;
}
void Renderer::setAllProj(){
    isProjYZ = 0;
    isProjXY = 0;
    isProjXZ = 0;
}

void Renderer::Step(glm::mat4 projection, glm::mat4 view, float scale){

    axes_program.use();
    axes_program.setUniform("projection", projection);
    axes_program.setUniform("view", view);
    axes.Draw(3);
    trace.Draw(current_step, 1.0f);

    sphere_program.use();
    sphere_program.setUniform("projection", projection);
    sphere_program.setUniform("view", view);
    glm::mat4 model = glm::translate(glm::mat4(1.0f), states[current_step][0]*scale);
    sphere_program.setUniform("model", model);
    sphere.Draw();
    
    if (current_step < steps_count && isRunning) current_step++;

}
