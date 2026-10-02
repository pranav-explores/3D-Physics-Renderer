#pragma once

#include "Mesh.hpp"
#include "Buffers.hpp"
#include "Body.hpp"
#include <glm/glm.hpp>



// Making an arrow class to show the bodies' vectors visually.

class Arrow {
    public:
        Mesh& head_mesh;
        BufferContainer& head_buffer_container;
        Mesh& tail_mesh;
        BufferContainer& tail_buffer_container;

        glm::vec4 color;
        // Texture to be done for cylinder's bases, curved surface, cone's base and cone's curved surface.
        bool visibility;

        glm::mat4 head_model;
        glm::mat3 head_normal_model; // Normals need to transform aswell as the body won't be aligned with
        //  it's normals after its transformation. it's mat3 cause normals don't need translation.
        glm::vec3 head_scale;
        glm::mat4 tail_model;
        glm::vec3 tail_scale;
        glm::mat3 tail_normal_model; // Normals need to transform aswell as the body won't be aligned with
        //  it's normals after its transformation. it's mat3 cause normals don't need translation.

        Body* target_body;
        glm::vec3* target_vector;
        bool null_vector;
        float scale_factor;

        bool has_texture;

        Arrow(
            Mesh& head_mesh,
            BufferContainer& head_buffer_container,
            glm::vec3 head_scale,
            Mesh& tail_mesh,
            BufferContainer& tail_buffer_container,
            glm::vec3 tail_scale,
            glm::vec4 color = {1.0f, 1.0f, 1.0f, 1.0f},
            float scale_factor = 1.0f / 50.0f,
            bool visibility = true
        );

        void UpdateModelMatrix();
};