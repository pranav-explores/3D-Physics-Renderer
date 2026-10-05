#include "Body.hpp"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>



// Making a body class to hold an object's data.

Body::Body(
    Mesh& mesh,
    BufferContainer& buffer_container,
    glm::vec4 color,
    float radius,
    float mass,
    glm::vec3 initial_pos,
    glm::vec3 initial_vel,
    glm::vec3 initial_acc,
    glm::quat initial_orientation,
    glm::vec3 initial_ang_vel,
    glm::vec3 initial_ang_acc
):
    mesh(mesh),
    buffer_container(buffer_container),
    color(color),
    radius(radius),
    mass(mass),
    pos(initial_pos),
    vel(initial_vel),
    acc(initial_acc),
    orientation(initial_orientation),
    ang_vel(initial_ang_vel),
    ang_acc(initial_ang_acc),
    model(1.0f),
    normal_model(1.0f),
    moment_of_inertia(1.0f),
    texture(nullptr),
    has_texture(false),
    show_vel(false),
    show_acc(false),
    show_ang_vel(false),
    show_ang_acc(false) {
        CalculateMOI();
        UpdateModelMatrix();
    }

Body::Body(
    Mesh& mesh,
    BufferContainer& buffer_container,
    Texture* texture,
    float radius,
    float mass,
    glm::vec3 initial_pos,
    glm::vec3 initial_vel,
    glm::vec3 initial_acc,
    glm::quat initial_orientation,
    glm::vec3 initial_ang_vel,
    glm::vec3 initial_ang_acc
):
    mesh(mesh),
    buffer_container(buffer_container),
    texture(texture),
    radius(radius),
    mass(mass),
    pos(initial_pos),
    vel(initial_vel),
    acc(initial_acc),
    orientation(initial_orientation),
    ang_vel(initial_ang_vel),
    ang_acc(initial_ang_acc),
    model(1.0f),
    normal_model(1.0f),
    moment_of_inertia(1.0f),
    color(glm::vec4({1.0f, 1.0f, 1.0f, 1.0f})),
    has_texture(true),
    show_vel(false),
    show_acc(false),
    show_ang_vel(false),
    show_ang_acc(false) {
        CalculateMOI();
        UpdateModelMatrix();
    }

void Body::UpdateModelMatrix() {
    model = (
        glm::translate(glm::mat4(1.0f), pos)
        *
        glm::mat4_cast(orientation)
        *
        glm::scale(glm::mat4(1.0f), glm::vec3(radius))
    );

    normal_model = glm::transpose(glm::inverse(model));
}
    
void Body::CalculateMOI() {
    moment_of_inertia = 2.0f / 5.0f * mass * (radius * radius);
}