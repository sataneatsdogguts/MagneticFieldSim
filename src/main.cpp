#include <glm/ext/matrix_float2x3.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/trigonometric.hpp>
#include <glm/mat2x3.hpp>
#include <iostream>
#include <glad/glad.h>
#include "math.h"
#include "window.h"

#include "shaders.h"

struct Particle{
    double charge;
    double mass;
    glm::vec3 start_coord;
    glm::vec3 start_velocity;
    double w;
};

float points[]{
    1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f,
    0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f,
    0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f
};

GLuint vao=0, vbo=0;

int main() {
    
    std::cout << "hello world!" << '\n';

    Window window(960, 1200, "title");
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(points), points,   GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3*sizeof(float), NULL);

    GLuint vs = glCreateShader(GL_VERTEX_SHADER);
    GLuint fs = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(vs, 1, &shader_v, nullptr);
    glShaderSource(fs, 1, &shader_f, nullptr);
    glCompileShader(vs);
    glCompileShader(fs);


    GLint success;
    GLchar infoLog[1024];

    glGetShaderiv(fs, GL_COMPILE_STATUS, &success);
        if (!success) {
            glGetShaderInfoLog(vs, 1024, NULL, infoLog);
            std::cout << "ОШИБКА КОМПИЛЯЦИИ ШЕЙДЕРА:\n" << infoLog << std::endl;
    }

    GLuint program = glCreateProgram();
    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);
    glUseProgram(program);
    // glBindVertexArray(0);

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
    glLineWidth(3); 
    glDrawArrays(GL_LINES, 0, 4);
        glfwSwapBuffers(window.getHandle());
        window.pollEvents();
    }

    return 0;
}
