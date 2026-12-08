#include "shapes.h"
#include <cstddef>

Axes3D::Axes3D(float l){
    len = l;
    float points[]{
        len, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 
        -len, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, len, 0.0f,  0.0f, 1.0f, 0.0f,
        0.0f, -len, 0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, len, 0.0f, 0.0f, 1.0f, 
        0.0f, 0.0f, -len, 0.0f, 0.0f, 1.0f,
    };
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(points), points,   GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6*sizeof(float), NULL);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6*sizeof(float), (void*)(3*sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);
}
void Axes3D::Draw(int width){
    glBindVertexArray(vao);
    glLineWidth(width); 
    glDrawArrays(GL_LINES, 0, 6);
}
