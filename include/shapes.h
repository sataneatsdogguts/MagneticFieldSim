#pragma once
#include <glad/glad.h>

class Axes3D{
    float len;
    GLuint vao, vbo;
    public:
    Axes3D(float l);
    void Draw(int width);
};

class Rect{
    float side;
    GLuint vao, vbo, ebo;

    public:
    Rect(float s, float r, float g, float b);
    void Draw();
};

class Sphere{
    int sectors;
    int rings;
    float angle_theta;
    float angle_phi;
    int index_count;
    GLuint vao, vbo, ebo;

    public:
    Sphere(int s, int r, float radius);
    void Draw();
};
