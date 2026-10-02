#define STB_IMAGE_IMPLEMENTATION

#include <stb_image.h>
#include "Image.hpp"
#include <iostream>



// Making an Image class for Texture class, analagous to Mesh class for VBO class.

Image::Image(const char* filename, int desired_channels_count) {
    stbi_set_flip_vertically_on_load(true);

    data = stbi_load(filename, &width, &height, &channels, desired_channels_count);

    if (data == nullptr) {
        std::cout << "Failed to load texture." << filename << "\n";
        return;
    }
}

Image::~Image() {
    Delete();
}

void Image::Delete() {
    stbi_image_free(data);
}