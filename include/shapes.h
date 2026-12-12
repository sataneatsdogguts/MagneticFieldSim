#pragma once
#include <glad/glad.h>
#include <vector>

class Axes3D{
    float len;
    GLuint vao, vbo;
    public:
    Axes3D() {vao = 0; vbo = 0; len = 0;}
    Axes3D(float l);
    ~Axes3D();
    void Draw(int width);
};

class Rect{
    float side;
    GLuint vao, vbo, ebo;

    public:
    Rect(float s, float r, float g, float b);
    ~Rect();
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
    Sphere();
    Sphere(int s, int r, float radius);
    ~Sphere();
    void Draw();
};

class Trace{
    GLuint vbo, vao;

    public:
    Trace(){vbo = 0; vao = 0;}
    Trace(std::vector<float> *points, float r, float g, float b);
    ~Trace();
    void Draw(int point_count, float size);
};
