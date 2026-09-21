#pragma once

#include "mesh.hpp"
#include "Image.hpp"
#include <glm/glm.hpp>



// Making a body class to hold an object's data.

class Body {
    public:
        glm::vec4 color;
        const Mesh& mesh;
        const Image* image;
        
        glm::mat4 model;

        float radius;
        float mass;
        glm::vec3 pos;
        glm::vec3 vel;
        glm::vec3 acc;

        const bool hasTexture;

        Body(
            const Mesh& mesh,
            glm::vec4 color = {1.0f, 1.0f, 1.0f, 1.0f},
            float radius = 1.0f, 
            float mass = 1.0f,
            glm::vec3 initial_pos = {0.0f, 0.0f, -5.0f},
            glm::vec3 initial_vel = {0.0f, 0.0f, 0.0f},
            glm::vec3 initial_acc = {0.0f, 0.0f, 0.0f}
        );

        Body(
            const Mesh& mesh,
            const Image* image,
            float radius = 1.0f, 
            float mass = 1.0f,
            glm::vec3 initial_pos = {0.0f, 0.0f, -5.0f},
            glm::vec3 initial_vel = {0.0f, 0.0f, 0.0f},
            glm::vec3 initial_acc = {0.0f, 0.0f, 0.0f}
        );
        
        // void Translate(glm::vec3 translate);

        void ScaleToRadius();

        void UpdateModelMatrix();
};