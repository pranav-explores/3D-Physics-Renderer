#pragma once

#include "Mesh.hpp"
#include "Image.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>



// Making a body class to hold an object's data.

class Body {
    public:
        glm::vec4 color;
        const Mesh& mesh;
        const Image* image;
        
        glm::mat4 model;

        float radius;
        float mass;
        float moment_of_inertia;
        glm::vec3 pos;
        glm::vec3 vel;
        glm::vec3 acc;
        glm::quat orientation;
        glm::vec3 ang_vel;
        glm::vec3 ang_acc;

        const bool hasTexture;

        Body(
            const Mesh& mesh,
            glm::vec4 color = {1.0f, 1.0f, 1.0f, 1.0f},
            float radius = 1.0f, 
            float mass = 1.0f,
            glm::vec3 initial_pos = {0.0f, 0.0f, -5.0f},
            glm::vec3 initial_vel = {0.0f, 0.0f, 0.0f},
            glm::vec3 initial_acc = {0.0f, 0.0f, 0.0f},
            glm::quat initial_orientation = {1.0f, 0.0f, 0.0f, 0.0f},
            glm::vec3 initial_ang_vel = {0.0f, 0.0f, 0.0f},
            glm::vec3 initial_ang_acc = {0.0f, 0.0f, 0.0f}
        );

        Body(
            const Mesh& mesh,
            const Image* image,
            float radius = 1.0f, 
            float mass = 1.0f,
            glm::vec3 initial_pos = {0.0f, 0.0f, -5.0f},
            glm::vec3 initial_vel = {0.0f, 0.0f, 0.0f},
            glm::vec3 initial_acc = {0.0f, 0.0f, 0.0f},
            glm::quat initial_orientation = {1.0f, 0.0f, 0.0f, 0.0f},
            glm::vec3 initial_ang_vel = {0.0f, 0.0f, 0.0f},
            glm::vec3 initial_ang_acc = {0.0f, 0.0f, 0.0f}
        );
        
        void UpdateModelMatrix();

        void CalculateMOI();
};