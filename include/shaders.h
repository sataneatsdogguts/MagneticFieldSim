#pragma once
#include <glad/glad.h>
#include <unordered_map>
#include <string>
#include <glm/ext/matrix_float4x4.hpp>

class Program{
    GLuint vs, fs, pr;
    std::unordered_map<std::string, GLuint> uniforms;
    GLuint getUniformLocation(const std::string &name);

    public:
    Program(const char* const v_sh, const char* const f_sh);
    void setUniform(const std::string &name, const float value);
    void setUniform(const std::string &name, const glm::mat4 &value);
    void use();
};

const char* const shader_v = R"(
#version 410 core
layout (location = 0) in vec3 vp;
layout (location = 1) in vec3 col;

out vec3 fragCol;

uniform float aspectRatio;
uniform mat4 view;
uniform mat4 projection;

void main() {
    gl_Position = projection*view*vec4(vp, 1.0 );
    fragCol = col;
})";

const char* const rect_shader = R"(
#version 410 core
layout (location = 0) in vec3 coord;
layout (location = 1) in vec3 color;

out vec3 fragCol;

uniform float aspectRatio;

void main(){
    gl_Position = vec4(coord.x, coord.y*aspectRatio, coord.z, 1.0);
    fragCol = color;
}
)";

const char* const shader_f = R"(
#version 410 core
in vec3 fragCol;
out vec4 frag_color;

void main() {
  frag_color = vec4(fragCol, 1.0);
})";
