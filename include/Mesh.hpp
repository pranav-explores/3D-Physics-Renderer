#pragma once

#include <vector>



// // Making a shape enum so that the bodies contain shape than the actual mesh data.

// enum Shape {
//     SPHERE,
//     CUBOID,
//     CYLINDER,
//     CONE
// };



// Making a mesh class to contain all the meshes/shapes.

class Mesh {
    public:
        std::vector<float> vertices;
        std::vector<unsigned int> indices;
};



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
        Cuboid();

        void CreateCuboid();

        void CreateIndices();
};



class Cylinder: public Mesh {
    public:
        unsigned int sectors;

        Cylinder(
            unsigned int sectors = 10
        );

        void CreateCylinder();

        void CreateIndices();
};



class Cone: public Mesh {
    public:
        unsigned int sectors;

        Cone(
            unsigned int sectors = 10
        );

        void CreateCone();

        void CreateIndices();
};