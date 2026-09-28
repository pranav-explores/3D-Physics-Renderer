#pragma once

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

class VAO {
    private:
        GLuint ID;

    public:
        VAO();

        void Bind();

        void ConfigureAttribute(GLuint attribute_index, GLint no_of_elements, GLsizei stride, size_t offset);

        void EnableAttributes(const std::vector<GLuint>& Attribute_indices);

        void Unbind();

        void Delete();
};



// Making a VBO class (Buffer to store the data on the GPU) for merging existing functions.

class VBO {
    private:
        GLuint ID;

    public:
        VBO();

        void Bind();

        void PutData(const Mesh& mesh);

        void Unbind();

        void Delete();
};



// Making an EBO class (Buffer to store the indices of the vertices) for merging existing functions.

class EBO {
    private:
        GLuint ID;

    public:
        EBO();

        void Bind();

        void PutData(const Mesh& mesh);

        void Unbind();

        void Delete();
};



// Making a container class to neatly hold the buffers and VAOs.

class BufferContainer {
    public:
        VAO vao;
        VBO vbo;
        EBO ebo;

        void ConfigPosNormUV(Mesh& data);
        
        void Delete();
};