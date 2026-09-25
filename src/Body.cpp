#include "Body.hpp"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>



// Making a body class to hold an object's data.

Body::Body(
    const Mesh& mesh,
    glm::vec4 color,
    float radius, 
    float mass,
    glm::vec3 initial_pos,
    glm::vec3 initial_vel,
    glm::vec3 initial_acc,
    glm::quat initial_orientation,
    glm::vec3 initial_ang_vel,
    glm::vec3 initial_ang_acc

)
    : radius(radius),
      mass(mass),
      pos(initial_pos),
      vel(initial_vel),
      acc(initial_acc),
      orientation(initial_orientation),
      ang_vel(initial_ang_vel),
      ang_acc(initial_ang_acc),
      color(color),
      mesh(mesh),
      image(nullptr),
      hasTexture(false),
      model(1.0f) {
        UpdateModelMatrix();
        CalculateMOI();
    }

Body::Body(
    const Mesh& mesh,
    const Image* image,
    float radius, 
    float mass,
    glm::vec3 initial_pos,
    glm::vec3 initial_vel,
    glm::vec3 initial_acc,
    glm::quat initial_orientation,
    glm::vec3 initial_ang_vel,
    glm::vec3 initial_ang_acc

)
    : radius(radius),
      mass(mass),
      pos(initial_pos),
      vel(initial_vel),
      acc(initial_acc),
      orientation(initial_orientation),
      ang_vel(initial_ang_vel),
      ang_acc(initial_ang_acc),
      image(image),
      mesh(mesh),
      color(glm::vec4({1.0f, 1.0f, 1.0f, 1.0f})),
      hasTexture(true),
      model(1.0f) {
        UpdateModelMatrix();
        CalculateMOI();
    }

void Body::UpdateModelMatrix() {
    model = (
        glm::translate(glm::mat4(1.0f), pos)
        *
        glm::mat4_cast(orientation)
        *
        glm::scale(glm::mat4(1.0f), glm::vec3(radius))
    );
}
    
void Body::CalculateMOI() {
    moment_of_inertia = 2.0f / 5.0f * mass * (radius * radius);
}