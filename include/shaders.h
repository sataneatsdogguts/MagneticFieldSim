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
    Program();
    void setUniform(const std::string &name, const float value);
    void setUniform(const std::string &name, const glm::mat4 &value);
    void use();
};

const char* const shader_v = R"(
#version 410 core
layout (location = 0) in vec3 vp;

out vec3 coord;

uniform float aspectRatio;
uniform mat4 view;
uniform mat4 projection;

void main() {
    gl_Position = projection*view*vec4(vp, 1.0 );
})";

const char* const shader_f = R"(
#version 410 core

out vec4 frag_colour;
uniform float color;
void main() {
  frag_colour = vec4( 0.2, 0.1, 0.4, 1.0 );
})";
