#include "Buffers.hpp"
#include "Mesh.hpp"
#include <glad/gl.h>
#include <vector>

// Mental model for VAOs and VBOs. Think of VBOs as blocks of data on a sheet of paper. Then
// you can imagine VAO as a stencil that only reveals the data it configured when it was
// binded to VertexArray. For example, if you bind VAO1 then bind VBO1, give VBO1 data, and
// assign attribute 0 to only some data (ex: first 3 out of every 10 numbers, coordinates) 
// of VBO1, then bind VBO2, give it data, and assign attribute 1 to some other data of VBO2
// (first 4 elements out of every 8 elements, color) and so on, then whenever you call VAO1,
// it will use VBO1's first 10 elements and VBO2 first 20 elements and etc. Later binding an
// EBO when VAO1 is active causes EBO to become a part of VBO1's stored state.

// More concisely, the VBO and EBO store the data. The VAO remembers which buffers
// and vertex attribute configurations should be used when that VAO is bound.



// Making a VAO class (Object that stores which buffers and what part of each buffer  should be processed 
// when a particular VAO is called, i.e how the data should be interpreted) for merging existing functions.


VAO::VAO() {
    glGenVertexArrays(1, &ID);
}

void VAO::Bind() {
    glBindVertexArray(ID);
}

void VAO::EnableAttributes(const std::vector<GLuint>& Attribute_indices) {
    for (int i = 0; i < Attribute_indices.size(); i++) {
        glEnableVertexAttribArray(Attribute_indices[i]);
    }
}

void VAO::ConfigureAttribute(GLuint attribute_index, GLint no_of_elements, GLsizei stride, std::size_t offset) {
    glVertexAttribPointer(attribute_index, no_of_elements, GL_FLOAT, GL_FALSE, stride, (void*)(offset));
}

void VAO::Unbind() {
    glBindVertexArray(0);
}

void VAO::Delete() {
    glDeleteVertexArrays(1, &ID);
}



// Making a VBO class (Buffer to store the data on the GPU) for merging existing functions.

VBO::VBO() {
    glGenBuffers(1, &ID);
}

void VBO::Bind() {
    glBindBuffer(GL_ARRAY_BUFFER, ID);
}

void VBO::PutData(const Mesh& mesh) {
    glBufferData(GL_ARRAY_BUFFER, mesh.vertices.size() * sizeof(mesh.vertices[0]), mesh.vertices.data(), GL_STATIC_DRAW);
}

void VBO::Unbind() {
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void VBO::Delete() {
    glDeleteBuffers(1, &ID);
}



// Making an EBO class (Buffer to store the indices of the vertices) for merging existing functions.

EBO::EBO() {
    glGenBuffers(1, &ID);
}

void EBO::Bind() {
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ID);
}

void EBO::PutData(const Mesh& mesh) {
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, mesh.indices.size() * sizeof(mesh.indices[0]), mesh.indices.data(), GL_STATIC_DRAW);
}

void EBO::Unbind() {
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}

void EBO::Delete() {
    glDeleteBuffers(1, &ID);
}



// Making a container class to neatly hold the buffers and VAOs.

void BufferContainer::ConfigPosNormUV(Mesh& data) {
    vao.Bind();

    vbo.Bind();
    vbo.PutData(data);

    vao.ConfigureAttribute(
        0,
        3,
        8 * sizeof(float),
        0
    );
    vao.ConfigureAttribute(
        1,
        3,
        8 * sizeof(float),
        3 * sizeof(float)
    );
    vao.ConfigureAttribute(
        2,
        2,
        8 * sizeof(float),
        6 * sizeof(float)
    );
    vao.EnableAttributes({0, 1, 2});

    ebo.Bind();
    ebo.PutData(data);

    vao.Unbind();
    vbo.Unbind();
    ebo.Unbind();
}

void BufferContainer::Delete() {
    vao.Delete();
    vbo.Delete();
    ebo.Delete();
}