#pragma once
#include <glad/glad.h>

class Program{
    GLuint vs, fs, pr;

    public:
    Program();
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
    gl_Position = vec4(vp, 1.0 );
})";

const char* const shader_f = R"(
#version 410 core

out vec4 frag_colour;
uniform float color;
void main() {
  frag_colour = vec4( 0.2, 0.1, 0.4, 1.0 );
})";
