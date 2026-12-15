#include <glm/ext/matrix_float2x3.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/mat2x3.hpp>
#include <iostream>
#include <glad/glad.h>
#include <vector>

#include "ui.h"
#include "physics.h"
#include "renderer.h"
#include "window.h"
#include "camera.h"
#include "simulationConfig.h"

int main() {
    std::cout << "hello world!" << '\n';

    //ОКНО И КАМЕРА
    Window window(960, 1200, "title");

    glm::mat4 view;
    glm::mat4 projection;
    float distance = 3.0f;
    Camera camera(15, 45, distance, 60.0f, glm::vec3(0.0f,0.0f,0.0f), window.getAspectRatio());

    //ИНИЦИАЛИЗАЦИЯ ОБЬЕКТОВ
    // Particle p {
    //     Consts::ELECTRON_CHARGE, 
    //     Consts::PROTON_MASS, 
    //     Consts::MAGNETIC_VECTOR,
    //     glm::vec3(0,0.0f,0), //стартовые коорды
    //     glm::vec3(100000.0f, 50000.0f, 10000.0f), //стартовая скорость 
    // };

    float lastTimeValue = 0;
    float dTime = 0;

    glEnable(GL_DEPTH_TEST);

    SimulationConfig conf;
    std::vector<glm::mat2x3> states = getStates(
                    300, 6, conf.getW(), 
                    glm::vec3(conf.st_vx, conf.st_vy, conf.st_vz), 
                    glm::vec3(conf.st_x, conf.st_y, conf.st_z)
            );
    Renderer renderer(states, conf.space_scale, 1.0f, 0.02f);
    UI ui(window.getHandle());
    bool isSet = 0;

    //ЦИКЛ ОТРИСОВКИ
    while (!window.shouldClose()){
        //проверка ввода
        if (window.isKeyPressed(Key::W)) camera.setPitch(dTime);
        if (window.isKeyPressed(Key::S)) camera.setPitch(-dTime);
        if (window.isKeyPressed(Key::A)) camera.setYaw(dTime);
        if (window.isKeyPressed(Key::D)) camera.setYaw(-dTime);
        if (window.isKeyPressed(Key::space)) conf.isRunning = !conf.isRunning;
        if (window.isKeyPressed(Key::Z)) conf.setProjXY();
        if (window.isKeyPressed(Key::Y)) conf.setProjXZ();
        if (window.isKeyPressed(Key::X)) conf.setProjYZ();
        if (window.isKeyPressed(Key::V)) conf.setAllProj();
        if (window.isKeyPressed(Key::esc)) break;
        window.pollEvents();

        float timeValue = window.getTime();
        dTime = timeValue - lastTimeValue;
        lastTimeValue = timeValue;
        
        if (conf.isProjXY){
            view = camera.getViewXY();
            projection = camera.getOrtho(window.getAspectRatio());
        }
        else if (conf.isProjXZ){
            view = camera.getViewXZ();
            projection = camera.getOrtho(window.getAspectRatio());
        }
        else if (conf.isProjYZ){
            view = camera.getViewYZ();
            projection = camera.getOrtho(window.getAspectRatio());
        }
        else {
            view = camera.getViewMatrix();
            projection = camera.getProjection(window.getAspectRatio());
        }

        window.clear(0.0f, 0.0f, 0.0f);

        renderer.Step(projection, view, conf.space_scale, conf.isRunning);
        ui.DrawPanel("simulatuin settings", conf, isSet);

        if (isSet){
            std::cout << "changed" << '\n';
            conf.isRunning = 0;
            states = getStates(
                    500, 6, conf.getW(), 
                    glm::vec3(conf.st_vx, conf.st_vy, conf.st_vz), 
                    glm::vec3(conf.st_x, conf.st_y, conf.st_z)
                        );
                    renderer.UpdateStates(states, conf.space_scale);
            isSet = 0;
        }

        ui.EndPanel();
        window.swapBuffers();
        
    }
    return 0;
}
