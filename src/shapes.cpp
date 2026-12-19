#include "shapes.h"
#include "physics.h"
#include <cmath>
#include <vector>

Axes3D::Axes3D(float l){
    len = l;
    float points[]{
        //coords            //color
        len, 0.0f, 0.0f,    1.0f, 0.0f, 0.0f, //x
        -len, 0.0f, 0.0f,   1.0f, 0.0f, 0.0f,
        0.0f, len, 0.0f,    0.0f, 1.0f, 0.0f, //y
        0.0f, -len, 0.0f,   0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, len,    0.0f, 0.0f, 1.0f, //z
        0.0f, 0.0f, -len,   0.0f, 0.0f, 1.0f,
    };
    glGenVertexArrays(1, &line_vao);
    glGenBuffers(1, &line_vbo);
    glBindVertexArray(line_vao);
    glBindBuffer(GL_ARRAY_BUFFER, line_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(points), points,   GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6*sizeof(float), NULL);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6*sizeof(float), (void*)(3*sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    float arrow_len = 0.05*len;
    float vertices[]{
        //coords                              //colors
        len, 0.0f, 0.0f,                     1.0f, 0.0f, 0.0f, //x arrow
        len - arrow_len, arrow_len/2, 0.0f,  1.0f, 0.0f, 0.0f,
        len - arrow_len, -arrow_len/2, 0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, len, 0.0f,                     0.0f, 1.0f, 0.0f, //y arrow
        -arrow_len/2, len - arrow_len, 0.0f, 0.0f, 1.0f, 0.0f,
        arrow_len/2, len -arrow_len, 0.0f,   0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, len,                     0.0f, 0.0f, 1.0f, //z arrow
        arrow_len/2, 0.0f, len - arrow_len,  0.0f, 0.0f, 1.0f,
        -arrow_len/2, 0.0f, len - arrow_len, 0.0f, 0.0f, 1.0f,
    };
    glGenVertexArrays(1, &arrow_vao);
    glGenBuffers(1, &arrow_vbo);
    glBindVertexArray(arrow_vao);
    glBindBuffer(GL_ARRAY_BUFFER, arrow_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices,   GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6*sizeof(float), NULL);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6*sizeof(float), (void*)(3*sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}
void Axes3D::Draw(int width){
    glBindVertexArray(line_vao);
    glLineWidth(width); 
    glDrawArrays(GL_LINES, 0, 6);
    glBindVertexArray(arrow_vao);
    glDrawArrays(GL_TRIANGLES, 0, 9);
    glBindVertexArray(0);
}

Axes3D::~Axes3D(){
    glDeleteVertexArrays(1, &line_vao);
    glDeleteBuffers(1, &line_vbo);
    line_vao = 0;
    line_vbo = 0;
}



Sphere::Sphere(int s, int r, float radius){
    sectors = s;
    rings = r;
    angle_theta = Consts::PI/rings;
    angle_phi = 2*Consts::PI/sectors;

    int vertex_count = (rings+1)*(sectors+1)*3;
    index_count = rings * sectors * 6;

    std::vector<float> vertices(vertex_count);
    std::vector<unsigned int> indices(index_count);

    int vIdx = 0;
    for (int i = 0; i <= rings; i++) {
        float theta = i * angle_theta;
        float y = radius * cos(theta);
        float xy = radius * sin(theta);

        for (int j = 0; j <= sectors; j++) {
            float phi = j *angle_phi;
            vertices[vIdx++] = xy * cos(phi);
            vertices[vIdx++] = y;
            vertices[vIdx++] = xy * sin(phi);
        }
    }
    int iIdx = 0;
    for (int i = 0; i < rings; i++) {
        int k1 = i * (sectors + 1);
        int k2 = k1 + sectors + 1;
        for (int j = 0; j < sectors; j++, k1++, k2++) {
           indices[iIdx++] = k1;
           indices[iIdx++] = k2;
           indices[iIdx++] = k1+1;
           
           indices[iIdx++] = k1 + 1;
           indices[iIdx++] = k2;
           indices[iIdx++] = k2 + 1;
        }
    }
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glGenBuffers(1, &ebo);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, vertex_count*sizeof(float), vertices.data(),   GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, index_count*sizeof(int), indices.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3*sizeof(float), NULL);
    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
};
void Sphere::Draw(){
    glBindVertexArray(vao);
    glDrawElements(GL_TRIANGLES,index_count, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
};

Sphere::~Sphere(){
    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &vbo);
    glDeleteBuffers(1, &ebo);
    vao = 0;
    vbo = 0;
    ebo = 0;
}



Trace::Trace(std::vector<float> *points, float r, float g, float b){
    std::vector<float> points_with_color(points->size()*2);
    int idx = 0;
    for (int i = 0; i < points->size(); i+=3) {
        points_with_color[idx++] = (*points)[i];
        points_with_color[idx++] = (*points)[i+1];
        points_with_color[idx++] = (*points)[i+2];
        points_with_color[idx++] = r;
        points_with_color[idx++] = g;
        points_with_color[idx++] = b;
    }
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, points->size()*2*sizeof(float), points_with_color.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6*sizeof(float), NULL);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6*sizeof(float), (void*)(3*sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}
void Trace::Draw(int point_count, float size){
    glBindVertexArray(vao);
    glPointSize(size);
    glDrawArrays(GL_POINTS, 0, point_count);
    glBindVertexArray(0);
}

Trace::~Trace(){
    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &vbo);
    vao = 0;
    vbo = 0;
}
