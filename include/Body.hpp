#pragma once

#include "Mesh.hpp"
#include "Texture.hpp"
#include "Buffers.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>



// Making a body class to hold an object's data.

class Body {
    public:
        Mesh& mesh;
        BufferContainer& buffer_container;

        glm::vec4 color;
        Texture* texture;
        
        glm::mat4 model;
        glm::mat3 normal_model; // Normals need to transform aswell as the body won't be aligned with
        //  it's normals after its transformation. it's mat3 cause normals don't need translation.

        float radius;
        float mass;
        float moment_of_inertia;
        glm::vec3 pos;
        glm::vec3 vel;
        glm::vec3 acc;
        glm::quat orientation;
        glm::vec3 ang_vel;
        glm::vec3 ang_acc;

        bool has_texture;

        bool show_vel;
        bool show_acc;
        bool show_ang_vel;
        bool show_ang_acc;

        Body(
            Mesh& mesh,
            BufferContainer& buffer_container,
            glm::vec4 color,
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
            Mesh& mesh,
           BufferContainer& buffer_container,
            Texture* texture,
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