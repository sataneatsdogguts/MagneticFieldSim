#include <glm/ext/matrix_float2x3.hpp>
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/mat2x3.hpp>
#include <glm/trigonometric.hpp>
#include <iostream>
#include <glad/glad.h>
#include <vector>

#include "ui.h"
#include "physics.h"
#include "renderer.h"
#include "window.h"
#include "camera.h"

struct Particle{
    double charge;
    double mass;
    glm::vec3 start_coord;
    glm::vec3 start_velocity;
    double w;
    glm::mat2x3 state;
};
// glm::mat4 projection = camera.getProjection();
// void setProjection(float AspectRatio){
//     camera.updateProjection(AspectRatio);
//     projection = camera.getProjection();
// };

int main() {
    // window.setUpdateARCallback(setProjection);
    std::cout << "hello world!" << '\n';

    float distance = 3.0f;
    //ОКНО И КАМЕРА
    Window window(960, 1200, "title");
    Camera camera(15, 45, distance, 60.0f, glm::vec3(0.0f,0.0f,0.0f), window.getAspectRatio());
    //ИНИЦИАЛИЗАЦИЯ ОБЬЕКТОВ
    Particle p {
        Consts::ELECTRON_CHARGE, 
        Consts::PROTON_MASS, 
        glm::vec3(0,10.4,0), //стартовые коорды
        glm::vec3(100000.0f, 1000.0f, 50000.0f), //стартовая скорость 
        Consts::MAGNETIC_VECTOR*Consts::ELECTRON_CHARGE/Consts::PROTON_MASS, //угловая скорость w
        glm::mat2x3(p.start_coord, p.start_velocity), //начальное положение
    };

    float lastTimeValue = 0;
    float dTime = 0;

    glEnable(GL_DEPTH_TEST);

    std::vector<glm::mat2x3> states = getStates(200, 10, p.w, p.start_velocity, p.start_coord);
    
    Renderer renderer(states, Consts::SPACE_SCALE, 1.0f, 0.03f);

    glm::mat4 view;
    glm::mat4 projection;

    UI ui(window.getHandle());

    //ЦИКЛ ОТРИСОВКИ
    while (!window.shouldClose()){
        
        window.pollEvents();

        //проверка ввода
        if (window.isKeyPressed(Key::W)) camera.setPitch(dTime);
        if (window.isKeyPressed(Key::S)) camera.setPitch(-dTime);
        if (window.isKeyPressed(Key::A)) camera.setYaw(dTime);
        if (window.isKeyPressed(Key::D)) camera.setYaw(-dTime);
        if (window.isKeyPressed(Key::space)) renderer.setRunning();
        if (window.isKeyPressed(Key::Z)) renderer.setProjXY();
        if (window.isKeyPressed(Key::Y)) renderer.setProjXZ();
        if (window.isKeyPressed(Key::X)) renderer.setProjYZ();
        if (window.isKeyPressed(Key::V)) renderer.setAllProj();
        if (window.isKeyPressed(Key::esc)) break;

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        float timeValue = window.getTime();
        dTime = timeValue - lastTimeValue;
        lastTimeValue = timeValue;
        
        if (renderer.getProjXY()){
            view = camera.getViewXY();
            projection = camera.getOrtho(window.getAspectRatio());
        }
        else if (renderer.getProjXZ()){
            view = camera.getViewXZ();
            projection = camera.getOrtho(window.getAspectRatio());
        }
        else if (renderer.getProjYZ()){
            view = camera.getViewYZ();
            projection = camera.getOrtho(window.getAspectRatio());
        }
        else {
            view = camera.getViewMatrix();
            projection = camera.getProjection(window.getAspectRatio());
        }

        renderer.Step(projection, view, Consts::SPACE_SCALE);
        ui.DrawPanel("hello world!");

        glfwSwapBuffers(window.getHandle());
    }
    return 0;
}
