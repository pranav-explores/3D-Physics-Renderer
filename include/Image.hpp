#pragma once



// Making an Image class for Texture class, analagous to Mesh class for VBO class.

class Image {
    public:
        unsigned char* data;
        int width;
        int height;
        int channels;

        Image(const char* filename, int desired_channels_count = 4);

        ~Image();

        void Delete();
};