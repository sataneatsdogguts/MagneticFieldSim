#pragma once
#include <glm/ext/matrix_float2x3.hpp>
#include <vector>

#include "shapes.h"
#include "shaders.h"

class Renderer{
    std::vector<glm::mat2x3> states;

    int steps_count;
    int current_step;

    bool isRunning;
    bool isProjXY;
    bool isProjXZ;
    bool isProjYZ;

    Trace trace;
    Sphere sphere;
    Axes3D axes;

    Program axes_program;
    Program sphere_program;

    public:
    Renderer(std::vector<glm::mat2x3> st, float scale, float width, float radius);
    void Step(glm::mat4 projection, glm::mat4 view, float scale);
    void setProjXY();
    void setProjXZ();
    void setProjYZ();
    void setAllProj();
    void setRunning(){isRunning = !isRunning;}
    bool getProjXY(){return isProjXY;}
    bool getProjXZ(){return isProjXZ;}
    bool getProjYZ(){return isProjYZ;}
};
