#pragma once
#include <glm/ext/matrix_float2x3.hpp>
#include <vector>
#include <array>

#include "shapes.h"
#include "shaders.h"

class Renderer{
    std::vector<std::array<double, 6>> states;

    int steps_count;
    int current_step;

    Trace *trace;
    Sphere sphere;
    Axes3D axes;

    Program axes_program;
    Program sphere_program;

    public:
    Renderer(std::vector<std::array<double, 6>> st, float scale, float width, float radius);
    ~Renderer();
    void UpdateStates(std::vector<std::array<double, 6>> st, float scale);
    void Step(glm::mat4 projection, glm::mat4 view, float scale, bool isRunning, int states_per_time);
};
