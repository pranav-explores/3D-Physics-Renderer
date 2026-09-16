#pragma once

#include <vector>



// Making a mesh class to contain all the meshes/shapes.

class Mesh {
    public:
        std::vector<float> vertices;
        std::vector<unsigned int> indices;
};

// Making a sphere shape.

class Sphere: public Mesh {
    public:
        unsigned int stacks;
        unsigned int sectors;

        Sphere(
            unsigned int stacks = 10, 
            unsigned int sectors = 10
        );

        void CreateSphere();

        void CreateIndices();
};

class Cuboid: public Mesh {
    public:
        void CreateCuboid();

        void CreateIndices();
};