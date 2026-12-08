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

const char* const rect_shader_v = R"(
#version 410 core
layout (location = 0) in vec3 coord;
layout (location = 1) in vec3 color;

out vec3 fragCol;
out vec3 fragCoord;

vec4 center = vec4(0,0,0, 1);
float side = 1.0/2.0;

uniform mat4 view;
uniform mat4 projection;

void main(){
    fragCoord = coord;
    fragCol = color;
    center = view*center;
    vec4 offset = vec4(coord.x*side, coord.y*side, 0,0);
    vec4 new_coord = center + offset;
    gl_Position = projection*(new_coord);
})";

const char* const rect_shader_f = R"(
#version 410 core
in vec3 fragCol;
in vec3 fragCoord;

out vec4 frag_color;

vec3 camera_pos = vec3(0,0,0);
float radius = 0.8;
float dist = 5;

void main() {
    vec3 ray_direction = vec3(fragCoord.x, fragCoord.y, -1.0);
    vec3 center = vec3(0,0,-dist);
    vec3 M = camera_pos - center;
    float a = dot(ray_direction, ray_direction);
    float b = 2*dot(M, ray_direction);
    float c = dot(M, M) - radius*radius;
    
    float D = b*b - 4*a*c;
    if (D < 0) discard;
    else{
        // float t1 = (-b + sqrt(D)) / (2*a);
        // float t2 = (-b - sqrt(D)) / (2*a);
        // if (t1 < 0 && t2 < 0) discard;
        // else {
        // float t;
        //     if (t1 < 0) t = t2;
        //     else if (t2 < 0) t = t1;
        //     else t = min(t1, t2);
        //     float P = camera_pos + ray_direction*t;
        // }
        frag_color = vec4(fragCol, 1.0);
    }

})";

const char* const shader_f = R"(
#version 410 core
in vec3 fragCol;
out vec4 frag_color;

void main() {
  frag_color = vec4(fragCol, 1.0);
})";
