#include "mesh.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>



// Created an shape enum in Mesh.hpp.



// Making a sphere shape.

Sphere::Sphere(
    unsigned int stacks, 
    unsigned int sectors
)
    : stacks(stacks), sectors(sectors) {
        CreateSphere();
        CreateIndices();
}

void Sphere::CreateSphere() { // Note: The starting and ending vertices of a stack are duplicated.
    
    // Adding the top stack/pole.

    vertices.push_back(0.0f);     // Coordinates (x, y, z) of the vertex.
    vertices.push_back(1.0f);
    vertices.push_back(0.0f);
    vertices.push_back(0.0f);     // Normal vector (nx, ny, nz) of the vertex. Uses the same values as vertex's coordinates because sphere's normals are (coords - center), i.e (coords - 0)
    vertices.push_back(1.0f);
    vertices.push_back(0.0f);
    vertices.push_back(0.0f);     // Texture (u, v) coordinates of the vertex.
    vertices.push_back(1.0f);

    // Adding the intermediate stacks/layers.

    for (int i = 1; i < stacks - 1; i++) {
        float phi = i * 180.0f / (stacks - 1);
        float v = 1.0f - phi / 180.0f;

        for (int j = 0; j < sectors + 1; j++) { // Note: Here, even though j = 0 and j = sectors correspond to the same coordinate, we duplicate them to apply texture coordinates (u = 0 and u = 1 refer to the same point on spheres).
            float theta = j * 360.0f / sectors;
            float u = theta / 360.0f;

            glm::vec3 coordinates = {
                1.0f * glm::sin(glm::radians(phi)) * glm::cos(glm::radians(theta)),
                1.0f * glm::cos(glm::radians(phi)),
                1.0f * glm::sin(glm::radians(phi)) * glm::sin(glm::radians(theta))
            };
            for (int k = 0; k < 3; k++) { // Vertex coordinates (x, y, z)
                vertices.push_back(coordinates[k]);
            }

            glm::vec3 vertex_normal = glm::normalize(coordinates);
            for (int k = 0; k < 3; k++) { // Normal vector (nx, ny, nz)
                vertices.push_back(vertex_normal[k]);
            }

            vertices.push_back(u);        // Texture coordinates (u, v)
            vertices.push_back(v);
        }
    }

    // Adding the bottom stack/pole.

    vertices.push_back(0.0f);     // Vertex coordinates (x, y, z)
    vertices.push_back(-1.0f);
    vertices.push_back(0.0f);
    vertices.push_back(0.0f);     // Normal vector (nx, ny, nz)
    vertices.push_back(-1.0f);
    vertices.push_back(0.0f);
    vertices.push_back(0.0f);     // Texture coordinates (u, v)
    vertices.push_back(0.0f);
}

void Sphere::CreateIndices() { // Note: The starting and ending vertices of a stack are duplicated. Hence, we use sectors + 1 instead of sectors.

    // Adding the top meshes.

    for (int j = 1; j < sectors + 1; j++) {
        indices.push_back(0);
        indices.push_back(j);
        indices.push_back(j + 1);
    }

    // Adding the intermediate meshes.

    for (int i = 1; i < stacks - 2; i++) {
        int offset = (sectors + 1) * (i - 1);

        for (int j = 1; j < sectors + 1; j++) {
            indices.push_back(offset + j);
            indices.push_back(offset + j + 1);
            indices.push_back(offset + sectors + 1 + j);

            indices.push_back(offset + j + 1);
            indices.push_back(offset + sectors + 1 + j);
            indices.push_back(offset + sectors + 1 + j + 1);

        }
    }

    // Adding the bottom meshes.

    for (int j = 1; j < sectors + 1; j++) {
        int offset = (sectors + 1) * (stacks - 3);

        indices.push_back(offset + j);
        indices.push_back(offset + j + 1);
        indices.push_back(offset + sectors + 2); // Index before pole is offset + sectors + 1.
    }
}



// Making a cuboid shape. Side lengths are 1 so it it intitally a cube, but you can later decide its sides individually.

Cuboid::Cuboid() {
    CreateCuboid();
    CreateIndices();
}



void Cuboid::CreateCuboid() {
    vertices = {
        //   COORDINATES   //    FACE NORMALS    // TEXTURE COORDINATES //

        // Back
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f, 0.0f, 0.0f,
         0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f, 1.0f, 0.0f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f, 1.0f, 1.0f,
        -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f, 0.0f, 1.0f,

        // Right
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f, 0.0f, 0.0f,
         0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f, 1.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f, 1.0f, 1.0f,
         0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f, 0.0f, 1.0f,

         // Front
         0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f, 0.0f, 0.0f,
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f, 1.0f, 0.0f,
        -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f, 1.0f, 1.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f, 0.0f, 1.0f,

        // Left
        -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f, 0.0f, 0.0f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f, 1.0f, 0.0f,
        -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f, 1.0f, 1.0f,
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f, 0.0f, 1.0f,

        // Top
        -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f, 0.0f, 0.0f,
         0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f, 1.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f, 1.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f, 0.0f, 1.0f,

        // Bottom
        -0.5f,  -0.5f, -0.5f,  0.0f, -1.0f, 0.0f, 0.0f, 0.0f,
        -0.5f,  -0.5f,  0.5f,  0.0f, -1.0f, 0.0f, 1.0f, 0.0f,
         0.5f,  -0.5f,  0.5f,  0.0f, -1.0f, 0.0f, 1.0f, 1.0f,
         0.5f,  -0.5f, -0.5f,  0.0f, -1.0f, 0.0f, 0.0f, 1.0f
    };
}

void Cuboid::CreateIndices() {
    indices = {

        // Back
        0, 1, 2,
        0, 2, 3,

        // Right
        4, 5, 6,
        4, 6, 7,

        // Front
        8, 9, 10,
        8, 10, 11,

        // Left
        12, 13, 14,
        12, 14, 15,

        // Top
        16, 17, 18,
        16, 18, 19,

        // Bottom
        20, 21, 22,
        20, 22, 23
    };
}



Cylinder::Cylinder(unsigned int sectors):
    sectors(sectors) {
    CreateCylinder();
    CreateIndices();
}

void Cylinder::CreateCylinder() {

    // Top circle's center

    vertices.push_back(0.0f); // Top circle's center
    vertices.push_back(0.5f);
    vertices.push_back(0.0f);
    vertices.push_back(0.0f); // Top center's normal
    vertices.push_back(1.0f);
    vertices.push_back(0.0f);
    vertices.push_back(0.5f); // Texture coordinates
    vertices.push_back(0.5f);

    // Top circle's circumference

    for (int i = 0; i < sectors + 1; i++) {
        float theta = i * 360.0f / sectors;

        glm::vec3 coordinates = {
            1.0f * glm::cos(glm::radians(theta)),
            0.5f,
            1.0f * glm::sin(glm::radians(theta))
        };
        for (int k = 0; k < 3; k++) { // Vertex coordinates (x, y, z)
            vertices.push_back(coordinates[k]);
        }

        vertices.push_back(0.0f);     // Face normals
        vertices.push_back(1.0f);
        vertices.push_back(0.0f);

        float u = 0.5f + 0.5f * coordinates.x;
        float v = 0.5f + 0.5f * coordinates.z;
        vertices.push_back(u);        // Texture coordinates
        vertices.push_back(v);
    }

    // Curved surface top part

    for (int i = 0; i < sectors + 1; i++) {
        float theta = i * 360.0f / sectors;
        float u = theta / 360.0f;
        float v = 1.0f;

        glm::vec3 coordinates = {
            1.0f * glm::cos(glm::radians(theta)),
            0.5f,
            1.0f * glm::sin(glm::radians(theta))
        };
        for (int k = 0; k < 3; k++) {       // Vertex coordinates (x, y, z)
            vertices.push_back(coordinates[k]);
        }

        vertices.push_back(coordinates.x); // Face normals
        vertices.push_back(0.0f);
        vertices.push_back(coordinates.z);

        vertices.push_back(u);              // Texture coordinates
        vertices.push_back(v);
    }

    // Curved surface bottom part

    for (int i = 0; i < sectors + 1; i++) {
        float theta = i * 360.0f / sectors;
        float u = theta / 360.0f;
        float v = 0.0f;

        glm::vec3 coordinates = {
            1.0f * glm::cos(glm::radians(theta)),
            -0.5f,
            1.0f * glm::sin(glm::radians(theta))
        };
        for (int k = 0; k < 3; k++) {       // Vertex coordinates (x, y, z)
            vertices.push_back(coordinates[k]);
        }

        vertices.push_back(coordinates.x); // Face normals
        vertices.push_back(0.0f);
        vertices.push_back(coordinates.z);

        vertices.push_back(u);              // Texture coordinates
        vertices.push_back(v);
    }

    // Bottom circle's circumference

    for (int i = 0; i < sectors + 1; i++) {
        float theta = i * 360.0f / sectors;

        glm::vec3 coordinates = {
            1.0f * glm::cos(glm::radians(theta)),
            -0.5f,
            1.0f * glm::sin(glm::radians(theta))
        };
        for (int k = 0; k < 3; k++) { // Vertex coordinates (x, y, z)
            vertices.push_back(coordinates[k]);
        }

        vertices.push_back(0.0f);     // Face normals
        vertices.push_back(-1.0f);
        vertices.push_back(0.0f);

        float u = 0.5f + 0.5f * coordinates.x;
        float v = 0.5f + 0.5f * coordinates.z;
        vertices.push_back(u);        // Texture coordinates
        vertices.push_back(v);
    }

    // Bottom circle's center

    vertices.push_back(0.0f); // Bottom circle's center
    vertices.push_back(-0.5f);
    vertices.push_back(0.0f);
    vertices.push_back(0.0f); // Bottom center's normal
    vertices.push_back(-1.0f);
    vertices.push_back(0.0f);
    vertices.push_back(0.5f); // Texture coordinates
    vertices.push_back(0.5f);
}

void Cylinder::CreateIndices() {

    // Top circle

    for (int i = 1; i < sectors + 1; i++) {
        indices.push_back(0);
        indices.push_back(i);
        indices.push_back(i + 1);
    }

    // Curved surface

    for (int i = 1; i < sectors + 1; i++) {
        indices.push_back(1 + sectors + 1 + i);
        indices.push_back(1 + sectors + 1 + i + 1);
        indices.push_back(1 + (sectors + 1) * 2 + i);

        indices.push_back(1 + sectors + 1 + i + 1);
        indices.push_back(1 + (sectors + 1) * 2 + i);
        indices.push_back(1 + (sectors + 1) * 2 + i + 1);
    }

    // Bottom circle 

    for (int i = 1; i < sectors + 1; i++) {
        indices.push_back(1 + (sectors + 1) * 3 + i);
        indices.push_back(1 + (sectors + 1) * 3 + i + 1);
        indices.push_back(1 + (sectors + 1) * 4 + 1);
    }
}



Cone::Cone(unsigned int sectors):
    sectors(sectors) {
    CreateCone();
    CreateIndices();
}

void Cone::CreateCone() { // Note that the cone's origin is on it's center of mass.
    
    // Apex. Note: The apex is duplicated for each point of the base as the normal at the apex is not well defined.

    for (int i = 0; i < sectors; i++) {
        float theta = i * 360.0f / sectors;

        vertices.push_back(0.0f); // Coordinates
        vertices.push_back(0.75f);
        vertices.push_back(0.0f);

        glm::vec3 vertex_normal = glm::normalize(
            glm::vec3(
                1.0f * glm::cos(glm::radians(theta)),
                1.0f,
                1.0f * glm::sin(glm::radians(theta))
            )
        );
        for (int k = 0; k < 3; k++) {
            vertices.push_back(vertex_normal[k]);
        }

        vertices.push_back(0.5f); // Texture coordinates
        vertices.push_back(0.5f);
    }

    // Curved surface

    for (int i = 0; i < sectors + 1; i++) {
        float theta = i * 360.0f / sectors;

        glm::vec3 coordinates = {
            1.0f * glm::cos(glm::radians(theta)),
            -0.25f,
            1.0f * glm::sin(glm::radians(theta))
        };
        for (int k = 0; k < 3; k++) {       // Vertex coordinates (x, y, z)
            vertices.push_back(coordinates[k]);
        }

        glm::vec3 vertex_normal = glm::normalize(
            glm::vec3(
                coordinates.x,
                1.0f,
                coordinates.z
            )
        );
        for (int k = 0; k < 3; k++) {       // Normal
            vertices.push_back(vertex_normal[k]);
        }

        float u = 0.5f + 0.5 * coordinates.x;
        float v = 0.5f + 0.5 * coordinates.z;
        vertices.push_back(u);              // Texture coordinates
        vertices.push_back(v);
    }

    // Bottom circle circumference

    for (int i = 0; i < sectors + 1; i++) {
        float theta = i * 360.0f / sectors;

        glm::vec3 coordinates = {
            1.0f * glm::cos(glm::radians(theta)),
            -0.25f,
            1.0f * glm::sin(glm::radians(theta))
        };
        for (int k = 0; k < 3; k++) {       // Vertex coordinates (x, y, z)
            vertices.push_back(coordinates[k]);
        }

        vertices.push_back(0.0f);
        vertices.push_back(-1.0f);
        vertices.push_back(0.0f);

        float u = 0.5f + 0.5 * coordinates.x;
        float v = 0.5f + 0.5 * coordinates.z;
        vertices.push_back(u);              // Texture coordinates
        vertices.push_back(v);
    }

    // Bottom circle center

    vertices.push_back(0.0f); // Coordinates
    vertices.push_back(-0.25f);
    vertices.push_back(0.0f);
    vertices.push_back(0.0f); // Normal
    vertices.push_back(-1.0f);
    vertices.push_back(0.0f);
    vertices.push_back(0.5f); // Texture coordinates
    vertices.push_back(0.5f);

}

void Cone::CreateIndices() {

    // Curved surface

    for (int i = 0; i < sectors; i++) {
        indices.push_back(i);
        indices.push_back(sectors + i);
        indices.push_back(sectors + i + 1);
    }

    // Bottom circle

    for (int i = 0; i < sectors + 1; i++) { 
        indices.push_back(sectors * 2 + 1 + i);
        indices.push_back(sectors * 2 + 1 + i + 1);
        indices.push_back(sectors * 3 + 2);
    }
}


// float vertices[] = {
//     //             COORDINATES             //        COLORS        //
//     -0.5f,  -1.0f / (sqrt(3) * 2.0f), 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
//      0.5f,  -1.0f / (sqrt(3) * 2.0f), 0.0f, 0.0f, 1.0f, 0.0f, 1.0f,
//      0.0f,   1.0f / (sqrt(3)),        0.0f, 0.0f, 0.0f, 1.0f, 1.0f,
//     -0.25f,  1.0f / (sqrt(3) * 4.0f), 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
//      0.25f,  1.0f / (sqrt(3) * 4.0f), 0.0f, 0.0f, 0.0f, 1.0f, 1.0f,
//      0.0f,  -1.0f / (sqrt(3) * 2.0f), 0.0f, 0.0f, 1.0f, 0.0f, 1.0f
// };

// GLuint indices[] = {
//     0, 5, 3,
//     5, 1, 4,
//     3, 4, 2
// };
