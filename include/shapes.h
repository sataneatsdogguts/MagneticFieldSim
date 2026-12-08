#pragma once
#include <glad/glad.h>

class Axes3D{
    float len = 1.0f;
    GLuint vao=0, vbo=0;
    public:
    Axes3D(float l);
    void Draw(int width);
};

