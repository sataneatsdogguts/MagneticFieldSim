#include <glm/ext/matrix_float2x3.hpp>
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/ext/vector_float4.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/mat2x3.hpp>
#include <iostream>
#include <glad/glad.h>
#include <vector>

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
    glm::mat2x3 state;
};

//ОКНО И КАМЕРА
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

    //ИНИЦИАЛИЗАЦИЯ ОБЬЕКТОВ
    Program axes_program(shader_v, shader_f);
    Program sphere_program(sphere_shader_v, shader_f);
    Axes3D axes(1.0f);
    Sphere sphere(32, 16, 0.05f);
    Particle p {
        Consts::ELECTRON_CHARGE, 
        Consts::PROTON_MASS, 
        glm::vec3(0,0,0), 
        glm::vec3(100000.0f, 0.0f, 50000.0f), 
        Consts::MAGNETIC_VECTOR*Consts::ELECTRON_CHARGE/Consts::PROTON_MASS,
        glm::mat2x3(p.start_coord, p.start_velocity),
    };

    const float FPS = 60.0f;
    const int spep_per_time = 200;

    float lastTimeValue = 0;
    float dTime = 0;

    glEnable(GL_DEPTH_TEST);

    std::vector<glm::mat2x3> states = getStates(200, 3, p.w, p.start_velocity, p.start_coord);
    for (int i = 0; i < 100; ++i) {
        printState(states[i]);
    }
    int i = 0;
    glm::mat4 model = glm::mat4(1.0f);

    //ЦИКЛ ОТРИСОВКИ
    while (!window.shouldClose()){
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        float timeValue = window.getTime();
        dTime += timeValue - lastTimeValue;
        lastTimeValue = timeValue;
        // std::cout << dTime << '\n';

        axes_program.use();
        axes_program.setUniform("projection", projection);
        axes_program.setUniform("view", camera.getViewMatrix());

        axes.Draw(3);
        sphere_program.use();
        sphere_program.setUniform("projection", projection);
        sphere_program.setUniform("view", camera.getViewMatrix());
        if (i != states.size()) {
            model = glm::translate(glm::mat4(1.0f), states[i][0]*0.01f*dTime);
            i++;
        };
        sphere_program.setUniform("model", model);
        sphere.Draw();
        glfwSwapBuffers(window.getHandle());
        window.pollEvents();
    }

    return 0;
}
