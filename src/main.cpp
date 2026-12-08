#include <glm/ext/matrix_float2x3.hpp>
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/ext/vector_float4.hpp>
#include <glm/trigonometric.hpp>
#include <glm/mat2x3.hpp>
#include <iostream>
#include <glad/glad.h>
#include "math.h"
#include "window.h"
#include "shaders.h"
#include "camera.h"
#include "shapes.h"

struct Particle{
    double charge;
    double mass;
    glm::vec3 start_coord;
    glm::vec3 start_velocity;
    double w;
};

Window window(960, 1200, "title");
float pitch = 15, yay = 45;
Camera camera(pitch, yay, 3, 60.0f, glm::vec3(0.0f,0.0f,0.0f), window.getAspectRatio());
glm::mat4 projection = camera.getProjection();
void setProjection(float AspectRatio){
    camera.updateProjection(AspectRatio);
    projection = camera.getProjection();
};


int main() {
    window.setUpdateARCallback(setProjection);
    std::cout << "hello world!" << '\n';

glDisable(GL_CULL_FACE);
    Program axes_program(shader_v, shader_f);
    // Program rect_program(rect_shader_v, rect_shader_f);
    Program sphere_program(sphere_shader_v, rect_shader_f);
    Axes3D axes(1.0f);
    Sphere sphere(32, 16, 0.5f);
    // Rect rect(0.5f, 1.0f, 0.0f, 0.0f);
    // glm::vec4 center(0.0f,0.0f,0.0f,1.0f);
    Particle p {
        Consts::ELECTRON_CHARGE, 
        Consts::PROTON_MASS, 
        glm::vec3(0,0,0), 
        glm::vec3(100000.0f, 0.0f, 50000.0f), 
        Consts::MAGNETIC_VECTOR*p.charge/p.mass
    };
    glm::vec3 velocity = getVelocityAnalytical(3e-7, p.start_velocity, p.w);
    glm::vec3 coord = getCoordAnalytical(3e-7, p.start_velocity, p.start_coord, p.w);

    std::cout << coord.x << '\n' << coord.y << '\n' << coord.z << '\n';
    std::cout << velocity.x << '\n' << velocity.y << '\n' << velocity.z << '\n';

    std::cout << '\n';

    glm::mat2x3 startState(p.start_coord, p.start_velocity);

    glm::mat2x3 res = getState_RK4(startState, 10000, 0, 3e-7, p.w);
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 3; j++) {
            std::cout << res [i][j] << '\n';
        }
    }

    float lastTimeValue = 0;
    float height = 0;
    while (!window.shouldClose()){

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        float timeValue = window.getTime();
        float dTime = timeValue - lastTimeValue;
        lastTimeValue = timeValue;
        height+=dTime;
        // std::cout << height << '\n';
        // center.y += dTime;
    
        // glEnable(GL_DEPTH_TEST);
        // rect_program.use();
        // rect_program.setUniform("projection", projection);
        // rect_program.setUniform("view", camera.getViewMatrix());
        // rect_program.setUniform("center", center);
        // rect_program.setUniform("side", 1.0f);
        // rect.Draw();
        glDisable(GL_DEPTH_TEST);
        axes_program.use();
        axes_program.setUniform("projection", projection);
        axes_program.setUniform("view", camera.getViewMatrix());

        axes.Draw(3);
        sphere_program.use();
        sphere_program.setUniform("projection", projection);
        sphere_program.setUniform("view", camera.getViewMatrix());
        sphere.Draw();
        glfwSwapBuffers(window.getHandle());
        window.pollEvents();
    }

    return 0;
}
