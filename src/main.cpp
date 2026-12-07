#include <glm/ext/matrix_float2x3.hpp>
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/trigonometric.hpp>
#include <glm/mat2x3.hpp>
#include <iostream>
#include <glad/glad.h>
#include "math.h"
#include "window.h"
#include "shaders.h"
#include "camera.h"


struct Particle{
    double charge;
    double mass;
    glm::vec3 start_coord;
    glm::vec3 start_velocity;
    double w;
};

float len = 1.0f;
float points[]{
    len, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 
    -len, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
    0.0f, len, 0.0f,  0.0f, 1.0f, 0.0f,
    0.0f, -len, 0.0f, 0.0f, 1.0f, 0.0f,
    0.0f, 0.0f, len, 0.0f, 0.0f, 1.0f, 
    0.0f, 0.0f, -len, 0.0f, 0.0f, 1.0f,
};

GLuint vao=0, vbo=0;

Window window(960, 1200, "title");
float pitch = 15, yay = 45;
Camera camera(pitch, yay, 3, 60.0f, glm::vec3(0.0f,0.0f,0.0f), window.getAspectRatio());
glm::mat4 projection = camera.getProjection();
void setProjection(float AspectRatio){
    camera.updateProjection(AspectRatio);
    projection = camera.getProjection();
};


    // window.setUpdateARCallback(const std::function<void (float)> &func);

int main() {
    window.setUpdateARCallback(setProjection);
    std::cout << "hello world!" << '\n';


    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(points), points,   GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6*sizeof(float), NULL);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6*sizeof(float), (void*)(3*sizeof(float)));
    glEnableVertexAttribArray(1);

    // glBindVertexArray(0);
    Program program;
    program.use();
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

    while (!window.shouldClose()){
    
        program.setUniform("projection", projection);
        program.setUniform("view", camera.getViewMatrix());

    glLineWidth(3); 
    glDrawArrays(GL_LINES, 0, 6);
        glfwSwapBuffers(window.getHandle());
        window.pollEvents();
    }

    return 0;
}
