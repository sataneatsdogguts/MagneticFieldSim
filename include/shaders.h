#pragma once
#include <glad/glad.h>
#include <unordered_map>
#include <string>
#include <glm/ext/matrix_float4x4.hpp>

class Program{ //программа, в которой хранятся шейдеры для отрисовки
    GLuint vs, fs, pr;
    std::unordered_map<std::string, GLuint> uniforms;
    GLuint getUniformLocation(const std::string &name);

    public:
    Program();
    ~Program();
    Program(const char* const v_sh, const char* const f_sh);
    void setUniform(const std::string &name, const float value);
    void setUniform(const std::string &name, const glm::mat4 &value);
    void setUniform(const std::string &name, const glm::vec4 &value);
    void use();
};
//обычный вершинный шейдер
//отвечает за положение пикселей в пространстве
const char* const shader_v = R"( 
#version 330 core
layout (location = 0) in vec3 vp;
layout (location = 1) in vec3 col;

out vec3 fragCol;

uniform mat4 view;
uniform mat4 projection;

void main() {
    gl_Position = projection*view*vec4(vp, 1.0 );
    fragCol = col;
})";
//вершинный шейдер для сферы, тут задан ЦВЕТ для сферы
//матрица model перемещает сферу, т.е. мы можем нарисовать ее один раз
//а затем просто перемещать с помощью передачи матрицы model
//это сделано для оптимизации
const char* const sphere_shader_v = R"(
#version 330 core
layout (location = 0) in vec3 vp;

out vec3 fragCol;

uniform mat4 view;
uniform mat4 projection;
uniform mat4 model;

void main() {
    gl_Position = projection*view*model*vec4(vp.x, vp.y, vp.z, 1.0 );
    fragCol = vec3(0.9686, 0.6745, 0.196);
})";

// фрагментарный шейдер, окрашивает пиксели в цвета
const char* const shader_f = R"(
#version 330 core
in vec3 fragCol;
out vec4 frag_color;

void main() {
  frag_color = vec4(fragCol, 1.0);
})";
