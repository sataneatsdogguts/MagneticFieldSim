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
    ~Program();
    Program(const char* const v_sh, const char* const f_sh);
    void setUniform(const std::string &name, const float value);
    void setUniform(const std::string &name, const glm::mat4 &value);
    void setUniform(const std::string &name, const glm::vec4 &value);
    void use();
};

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

const char* const rect_shader_v = R"(
#version 330 core
layout (location = 0) in vec3 coord;
layout (location = 1) in vec3 color;

out vec3 fragCol;
out vec3 fragCoord;
flat out vec3 fragCenter;

uniform vec4 center;
uniform float side;

uniform mat4 view;
uniform mat4 projection;

void main(){
    fragCoord = coord;
    fragCol = color;
    vec4 offset = vec4(coord.x*side/2.0, coord.y*side/2.0, 0,0);
    vec4 new_coord = view*center;
    fragCenter = new_coord.xyz; 
    new_coord = new_coord + offset;
    gl_Position = projection*(new_coord);
})";

const char* const rect_shader_f = R"(
#version 330 core
in vec3 fragCol;
in vec3 fragCoord;
flat in vec3 fragCenter;

out vec4 frag_color;

float radius = 0.8;
float dist = 5;

void main() {
    vec3 ray_direction = vec3(fragCoord.x, fragCoord.y, -1.0);
    vec3 M = - fragCenter;
    float a = dot(ray_direction, ray_direction);
    float b = 2.0*dot(M, ray_direction);
    float c = dot(M, M) - radius*radius;
    
    float D = b*b - 4.0*a*c;
    if (D < 0) discard;
    frag_color = vec4(1.0, 0.0, 0.0, 1.0);
})";

const char* const shader_f = R"(
#version 330 core
in vec3 fragCol;
out vec4 frag_color;

void main() {
  frag_color = vec4(fragCol, 1.0);
})";
