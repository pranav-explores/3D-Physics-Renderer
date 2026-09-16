#pragma once

#include "Mesh.hpp"
#include <glm/glm.hpp>



class Light {
    public:
        glm::vec4 color;
        const Mesh& mesh;
        glm::mat4 model;

        float radius;
        glm::vec3 pos;

        Light(const Mesh& mesh, glm::vec3 pos = {0.0f, 0.0f, 0.0f}, glm::vec4 color = {1.0f, 1.0f, 1.0f, 1.0f}, float radius = 1.0f);

        void ScaleToRadius();

        void UpdateModelMatrix();
};