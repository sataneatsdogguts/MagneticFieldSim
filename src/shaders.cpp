#include "shaders.h"
#include <iostream>
#include <glm/gtc/type_ptr.hpp>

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

