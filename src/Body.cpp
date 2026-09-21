#include "Body.hpp"
#include <glm/gtc/matrix_transform.hpp>



// Making a body class to hold an object's data.

Body::Body(
    const Mesh& mesh,
    glm::vec4 color,
    float radius, 
    float mass,
    glm::vec3 initial_pos,
    glm::vec3 initial_vel,
    glm::vec3 initial_acc

)
    : radius(radius),
      mass(mass),
      pos(initial_pos),
      vel(initial_vel),
      acc(initial_acc),
      color(color),
      mesh(mesh),
      image(nullptr),
      hasTexture(false),
      model(1.0f) {
        ScaleToRadius();
        UpdateModelMatrix();
    }

Body::Body(
    const Mesh& mesh,
    const Image* image,
    float radius, 
    float mass,
    glm::vec3 initial_pos,
    glm::vec3 initial_vel,
    glm::vec3 initial_acc

)
    : radius(radius),
      mass(mass),
      pos(initial_pos),
      vel(initial_vel),
      acc(initial_acc),
      image(image),
      mesh(mesh),
      color(glm::vec4({1.0f, 1.0f, 1.0f, 1.0f})),
      hasTexture(true),
      model(1.0f) {
        ScaleToRadius();
        UpdateModelMatrix();
    }

// void Body::Translate(glm::vec3 translate) {
//     model = glm::translate(model, translate);
// }

void Body::ScaleToRadius() {
    model = glm::scale(model, glm::vec3(radius));
}

void Body::UpdateModelMatrix() {
    model = glm::translate(glm::mat4(1.0f), pos);
    ScaleToRadius();
}