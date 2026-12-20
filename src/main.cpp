#include <glm/ext/vector_float3.hpp>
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
    const float SIMULATION_TIME = 0.002;  //c

    //ОКНО И КАМЕРА
    Window window(960, 1200, "MagneticFieldParticleSimulation");

    glm::mat4 view;
    glm::mat4 projection;
    Camera camera(15, 45, 2.0f, 60.0f, glm::vec3(0.0f,0.0f,0.0f), window.getAspectRatio());

    SimulationConfig conf;
    std::vector<Equation> states = getStates(
                    SIMULATION_TIME, 
                    conf.getCharge()/conf.getMass(),
                    conf.getMgGradient(),
                    {conf.st_vx, conf.st_vy, conf.st_vz,
                    conf.st_x, conf.st_y, conf.st_z},
                    glm::vec3(conf.getMgX(), conf.getMgY(), conf.getMgZ()),
                    conf.magnetic_field_type
            );
    Renderer renderer(states, conf.space_scale, 1.0f, 0.01f);
    UI ui(window.getHandle());
    bool isSet = 0;

    //ЦИКЛ ОТРИСОВКИ
    while (!window.shouldClose()){

        //проверка ввода
        float dTime = window.getDeltaTime();
        if (window.isKeyPressed(Key::W)) camera.setPitch(dTime);
        if (window.isKeyPressed(Key::S)) camera.setPitch(-dTime);
        if (window.isKeyPressed(Key::A)) camera.setYaw(dTime);
        if (window.isKeyPressed(Key::D)) camera.setYaw(-dTime);
        if (window.isKeyPressed(Key::UP)) camera.setDistansce(1);
        if (window.isKeyPressed(Key::DOWN)) camera.setDistansce(-1);
        if (window.isKeyPressed(Key::space)) conf.isRunning = !conf.isRunning;
        if (window.isKeyPressed(Key::Z)) conf.setProjXY();
        if (window.isKeyPressed(Key::Y)) conf.setProjXZ();
        if (window.isKeyPressed(Key::X)) conf.setProjYZ();
        if (window.isKeyPressed(Key::V)) conf.setAllProj();
        if (window.isKeyPressed(Key::esc)) break;
        window.pollEvents();
       
        //смена проекций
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

        window.clear(0.0f, 0.0f, 0.0f); //чистка текущего кадра
        
        //отрисовка нового состояния анимации
        renderer.Step(projection, view, conf.space_scale, conf.isRunning, conf.animSpeed);
        //отрисовка интерфейса
        ui.DrawPanel("simulation settings", conf, isSet);

        if (isSet){ //создания новых обьектов при смене входных данных
            std::cout << "changed" << '\n';
            conf.isRunning = 0;
            states = getStates(
                    SIMULATION_TIME, 
                    conf.getCharge()/conf.getMass(),
                    conf.getMgGradient(),
                    {conf.st_vx, conf.st_vy, conf.st_vz,
                    conf.st_x, conf.st_y, conf.st_z},
                    glm::vec3(conf.getMgX(), conf.getMgY(), conf.getMgZ()),
                    conf.magnetic_field_type
            );
                    renderer.UpdateStates(states, conf.space_scale);
            isSet = 0;
        }

        ui.EndPanel();
        window.swapBuffers(); //смена кадров
    }
    return 0;
}
