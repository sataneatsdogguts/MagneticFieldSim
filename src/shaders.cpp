#include "shaders.h"
#include <iostream>
#include <glm/gtc/type_ptr.hpp>

Program::Program(const char* const v_sh, const char* const f_sh){
    vs = glCreateShader(GL_VERTEX_SHADER);
    fs = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(vs, 1, &v_sh, nullptr);
    glShaderSource(fs, 1, &f_sh, nullptr);
    glCompileShader(vs);
    glCompileShader(fs);

    GLint success=0;
    GLchar infoLog[1024];

        glGetShaderiv(vs, GL_COMPILE_STATUS, &success);
        if (!success) {
            std::cerr << "ОШИБКА КОМПИЛЯЦИИ ШЕЙДЕРА:\n" << '\n';
            glGetShaderInfoLog(vs, 1024, NULL, infoLog);
            std::cerr << infoLog << '\n';
        }
        success = 0;
        glGetShaderiv(fs, GL_COMPILE_STATUS, &success);
        if (!success) {
            std::cerr << "ОШИБКА КОМПИЛЯЦИИ ШЕЙДЕРА:\n" << '\n';
            glGetShaderInfoLog(fs, 1024, NULL, infoLog);
            std::cerr << infoLog << '\n';
        }
        success = 0;
    pr = glCreateProgram();
    glAttachShader(pr, vs);
    glAttachShader(pr, fs);
    glLinkProgram(pr);

        glGetProgramiv(pr, GL_LINK_STATUS, &success);
        if(!success){
            std::cerr << "ОШИБКА ЛИНКОВКИ ПРОГРАММЫ:\n" << '\n';
            glGetShaderInfoLog(fs, 1024, NULL, infoLog);
            std::cerr << infoLog << '\n';
        }
};
Program::~Program(){
    glDeleteProgram(pr);
}

void Program::use(){
    glUseProgram(pr);
}

GLuint Program::getUniformLocation(const std::string &name){
    auto it = uniforms.find(name);
    if (it != uniforms.end()) return it->second;
    GLuint location = glGetUniformLocation(pr, name.c_str());
    uniforms[name] = location;
    return location;
}

void Program::setUniform(const std::string &name, const float value){
    glUniform1f(getUniformLocation(name), value);
}

void Program::setUniform(const std::string &name, const glm::mat4 &value){
    glUniformMatrix4fv(getUniformLocation(name), 1, GL_FALSE, glm::value_ptr(value));
}
void Program::setUniform(const std::string &name, const glm::vec4 &value){
    glUniform4fv(getUniformLocation(name), 1, glm::value_ptr(value));
}

