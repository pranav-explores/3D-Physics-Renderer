#include "mesh.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>



// Making a sphere shape.

Sphere::Sphere(
    unsigned int stacks, 
    unsigned int sectors
)
    : stacks(stacks), sectors(sectors) {
        CreateSphere();
        CreateIndices();
}

void Sphere::CreateSphere() {
    
    // Adding the top stack/pole.

    vertices.push_back(0.0f);     // x, y and z coordinates of the vertex.
    vertices.push_back(1.0f);
    vertices.push_back(0.0f);
    vertices.push_back(0.0f);     // Normal vector of the vertex. Uses the same values as vertex's coordinates because sphere's normals are (coords - center), i.e (coords - 0)
    vertices.push_back(1.0f);
    vertices.push_back(0.0f);

    // Adding the intermediate stacks/layers.

    for (int i = 1; i < stacks - 1; i++) {
        float phi = i * 180.0f / (stacks - 1);

        for (int j = 0; j < sectors; j++) {
            float theta = j * 360.0f / sectors;
            glm::vec3 coordinates = {
                1.0f * glm::sin(glm::radians(phi)) * glm::cos(glm::radians(theta)),
                1.0f * glm::cos(glm::radians(phi)),
                1.0f * glm::sin(glm::radians(phi)) * glm::sin(glm::radians(theta))
            };
            
            for (int k = 0; k < 3; k++) { // Vertex coordinates
                vertices.push_back(coordinates[k]);
            }
            glm::vec3 vertex_normal = glm::normalize(coordinates);
            for (int k = 0; k < 3; k++) { // Normal vector
                vertices.push_back(vertex_normal[k]);
            }
        }
    }

    // Adding the bottom stack/pole.

    vertices.push_back(0.0f);     // Vertex coordinates
    vertices.push_back(-1.0f);
    vertices.push_back(0.0f);
    vertices.push_back(0.0f);     // Normal vector
    vertices.push_back(-1.0f);
    vertices.push_back(0.0f);
}

void Sphere::CreateIndices() {

    // Adding the top meshes.

    for (int j = 1; j < sectors + 1; j++) {
        indices.push_back(0);
        indices.push_back(j);
        indices.push_back((j % sectors) + 1);
    }

    // Adding the intermediate meshes.

    for (int i = 1; i < stacks - 2; i++) {
        int offset = sectors * (i - 1);

        for (int j = 1; j < sectors + 1; j++) {
            indices.push_back(offset + j);
            indices.push_back(offset + (j % sectors) + 1);
            indices.push_back(offset + sectors + j);

            indices.push_back(offset + (j % sectors) + 1);
            indices.push_back(offset + sectors + j);
            indices.push_back(offset + sectors + (j % sectors) + 1);

        }
    }

    // Adding the bottom meshes.

    for (int j = 1; j < sectors + 1; j++) {
        int offset = sectors * (stacks - 3);

        indices.push_back(offset + j);
        indices.push_back(offset + (j % sectors) + 1);
        indices.push_back(offset + sectors + 1);
    }
}



// // Making a cuboid shape. Side lengths are 1 so it it intitally a cube, but you can later decide its sides individually.

// void Cuboid::CreateCuboid() {
//     vertices = { // Right now it is in the form Coordianates, Color. Change it to Coordinates, Normals.
//         -0.5f, -0.5f,  0.5f, 0.5f, 0.0f, 0.0f, 0.5f, 
//          0.5f, -0.5f,  0.5f, 0.0f, 0.5f, 0.0f, 0.5f,
//          0.5f,  0.5f,  0.5f, 0.0f, 0.0f, 0.5f, 0.5f,
//         -0.5f,  0.5f,  0.5f, 0.5f, 0.5f, 0.5f, 0.5f,
//         -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, 0.5f, 0.5f,
//          0.5f, -0.5f, -0.5f, 0.5f, 0.5f, 0.5f, 0.5f,
//          0.5f,  0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 0.5f,
//         -0.5f,  0.5f, -0.5f, 0.0f, 0.5f, 0.0f, 0.5f,
//     };
// }

// void Cuboid::CreateIndices() {
//     indices = {
//         0, 1, 2,
//         0, 2, 3,
//         4, 5, 6,
//         4, 6, 7,
//         0, 3, 4,
//         3, 4, 7,
//         1, 2, 5,
//         2, 5, 6,
//         0, 1, 4,
//         1, 4, 5,
//         2, 3, 7,
//         2, 6, 7
//     };
// }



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
