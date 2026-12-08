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
    glGenBuffers(1, &vbo);
    glBindVertexArray(vao);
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
    glBindVertexArray(0);
}

Rect::Rect(float s, float r, float g, float b){
    float side = s;
    float vertices[]{
        -side, side, 0.0f, r, g, b,
        side, side, 0.0f, r, g, b,
        side, -side, 0.0f,r, g, b,
        -side, -side, 0.0f, r, g, b
    };
    unsigned int indices[]{
        0, 1, 2,
        2, 3, 0
    };
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glGenBuffers(1, &ebo);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices,   GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6*sizeof(float), NULL);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6*sizeof(float), (void*)(3*sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);
};
void Rect::Draw(){
    glBindVertexArray(vao);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
};
