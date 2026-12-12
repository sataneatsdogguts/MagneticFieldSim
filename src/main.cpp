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
float distance = 3.0f;
//ОКНО И КАМЕРА
Window window(960, 1200, "title");
Camera camera(15, 45, distance, 60.0f, glm::vec3(0.0f,0.0f,0.0f), window.getAspectRatio());
glm::mat4 projection = camera.getProjection();
void setProjection(float AspectRatio){
    camera.updateProjection(AspectRatio);
    projection = camera.getProjection();
};

int main() {
    window.setUpdateARCallback(setProjection);
    std::cout << "hello world!" << '\n';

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
    glm::mat4 model = glm::mat4(1.0f);
    
    Renderer renderer(states, Consts::SPACE_SCALE, 1.0f, 0.01f);
    bool isRunning = 0;
    bool isProjXY = 0;


    glm::mat4 view;
    glm::mat4 projection;

    //ЦИКЛ ОТРИСОВКИ
    while (!window.shouldClose()){
    
        //проверка ввода
        if (window.isKeyPressed(Key::W)) camera.setPitch(dTime);
        if (window.isKeyPressed(Key::S)) camera.setPitch(-dTime);
        if (window.isKeyPressed(Key::A)) camera.setYaw(dTime);
        if (window.isKeyPressed(Key::D)) camera.setYaw(-dTime);
        if (window.isKeyPressed(Key::space)) isRunning = !isRunning;
        if (window.isKeyPressed(Key::Z)) isProjXY = !isProjXY;
        if (window.isKeyPressed(Key::esc)) break;

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        float timeValue = window.getTime();
        dTime = timeValue - lastTimeValue;
        lastTimeValue = timeValue;
        
        if (isProjXY){
            view = camera.getViewMatrixProj();
            projection = camera.getProjectionXY(1.0f, window.getAspectRatio());
        }
        else {
            view = camera.getViewMatrix();
            projection = camera.getProjection();
        }

        renderer.Step(projection, view, Consts::SPACE_SCALE);
        if (isRunning) renderer.updateStep();

        glfwSwapBuffers(window.getHandle());
        window.pollEvents();
    }

    return 0;
}
