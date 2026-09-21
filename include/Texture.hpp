#pragma once

#include "Image.hpp"
#include <glad/gl.h>



// Making a Texture class. Right now it's for 2D surfaces.

class Texture {
    private:
        GLuint ID;

    public:
        

        Texture();

        void Bind();

        void PutData(const Image& image);

        void Configure(GLint s_wrap_mode = GL_REPEAT, GLint t_wrap_mode = GL_REPEAT, GLint mag_filter = GL_NEAREST, GLint min_filter = GL_NEAREST_MIPMAP_LINEAR);

        void Unbind();

        void Delete();
};