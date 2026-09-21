#include "Texture.hpp"
#include <Image.hpp>
#include <glad/gl.h>
#include <iostream>



// Making a Texture class. Right now it's for 2D surfaces.

Texture::Texture() {
    glGenTextures(1, &ID);
}

void Texture::Bind() {
    glBindTexture(GL_TEXTURE_2D, ID);
}

void Texture::PutData(const Image& image) { // Right now the 3rd and 7th arguments are hardcoded to be rgba.
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, image.width, image.height, 0, GL_RGBA, GL_UNSIGNED_BYTE, image.data);
}

void Texture::Configure(GLint s_wrap_mode, GLint t_wrap_mode, GLint mag_filter, GLint min_filter) {
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, s_wrap_mode);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, t_wrap_mode);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, mag_filter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, min_filter);

    glGenerateMipmap(GL_TEXTURE_2D);   
}

void Texture::Unbind() {
    glBindTexture(GL_TEXTURE_2D, 0);
}

void Texture::Delete() {
    glDeleteTextures(1, &ID);
}