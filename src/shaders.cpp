#include "shaders.h"
#include <iostream>

Program::Program(){
    vs = glCreateShader(GL_VERTEX_SHADER);
    fs = glCreateShader(GL_FRAGMENT_SHADER);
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
    pr = glCreateProgram();
    glAttachShader(pr, vs);
    glAttachShader(pr, fs);
    glLinkProgram(pr);
};
void Program::use(){
    glUseProgram(pr);
}

