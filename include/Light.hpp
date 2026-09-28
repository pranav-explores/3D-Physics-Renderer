#pragma once

#include "Mesh.hpp"
#include "Buffers.hpp"
#include <glm/glm.hpp>



class Light {
    public:
        Mesh& mesh;
        BufferContainer& buffer_container;

        glm::vec4 color;

        glm::mat4 model;

        float radius;
        glm::vec3 pos;

        Light(
            Mesh& mesh,
            BufferContainer& buffer_container,
            glm::vec4 color = {1.0f, 1.0f, 1.0f, 1.0f},
            float radius = 1.0f,
            glm::vec3 pos = {0.0f, 0.0f, 0.0f}
        );

        void UpdateModelMatrix();
};