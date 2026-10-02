#include "Light.hpp"
#include <glm/gtc/matrix_transform.hpp>



Light::Light(
    Mesh& mesh,
    BufferContainer& buffer_container,
    glm::vec4 color,
    float radius,
    glm::vec3 pos

):
    mesh(mesh),
    buffer_container(buffer_container),
    color(color),
    radius(radius),
    pos(pos),
    model(1.0f),
    normal_model(1.0f) {
        UpdateModelMatrix();
    }



void Light::UpdateModelMatrix() {
    model = (
        glm::translate(glm::mat4(1.0f), pos)
        *
        glm::scale(glm::mat4(1.0f), glm::vec3(radius))
    );

    normal_model = glm::transpose(glm::inverse(model));
}