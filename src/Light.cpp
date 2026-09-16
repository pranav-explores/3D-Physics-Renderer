#include "Light.hpp"
#include <glm/gtc/matrix_transform.hpp>



Light::Light(
    const Mesh& mesh,
    glm::vec3 pos,
    glm::vec4 color,
    float radius
)
    : pos(pos),
      radius(radius),
      color(color),
      mesh(mesh),
      model(1.0f) {
        UpdateModelMatrix();
    }

void Light::ScaleToRadius() {
    model = glm::scale(model, glm::vec3(radius));
}

void Light::UpdateModelMatrix() {
    model = glm::translate(glm::mat4(1.0f), pos);
    ScaleToRadius();
}