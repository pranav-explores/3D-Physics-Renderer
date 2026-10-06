#include "Arrow.hpp"
#include <glm/gtc/matrix_transform.hpp>



// Making an arrow class to show the bodies' vectors visually.

Arrow::Arrow(
    Mesh& head_mesh,
    BufferContainer& head_buffer_container,
    glm::vec3 head_scale,
    Mesh& tail_mesh,
    BufferContainer& tail_buffer_container,
    glm::vec3 tail_scale,
    glm::vec4 color,
    float scale_factor,
    bool visibility
):
    head_mesh(head_mesh),
    head_buffer_container(head_buffer_container),
    head_scale(head_scale),
    tail_mesh(tail_mesh),
    tail_buffer_container(tail_buffer_container),
    tail_scale(tail_scale),
    color(color),
    visibility(visibility),
    scale_factor(scale_factor),
    target_body(nullptr),
    target_vector(nullptr),
    null_vector(false),
    has_texture(false),
    head_model(1.0f),
    head_normal_model(1.0f),
    tail_model(1.0f),
    tail_normal_model(1.0f) {}

void Arrow::UpdateModelMatrix() {
    float target_vector_magnitude = glm::length(*target_vector);
    if (target_vector_magnitude < 0.00001f) {
        null_vector = true;
    }
    else {
        null_vector = false;

        glm::vec3 from = {0.0f, 1.0f, 0.0f};
        glm::vec3 to = glm::normalize(*target_vector);

        glm::mat4 rotation;

        float dot = glm::dot(from, to);
        float angle = glm::acos(dot);

        if (dot > 0.99999f) {
            rotation = glm::mat4(1.0f);
        }
        else if (dot < -0.99999f) {
            rotation = glm::rotate(glm::mat4(1.0f), angle, glm::vec3({1.0f, 0.0f, 0.0f}));
        }
        else{
            glm::vec3 axis = glm::normalize(glm::cross(from, to));
            rotation = glm::rotate(glm::mat4(1.0f), angle, axis);
        }

        float tail_length = target_vector_magnitude * scale_factor;

        head_model = (
            glm::translate(glm::mat4(1.0f), target_body->pos + (target_body->radius) * to)
            *
            rotation
            *
            glm::translate(glm::mat4(1.0f), glm::vec3({0.0f, 0.25f * head_scale.y + 1.0f * tail_scale.y * tail_length, 0.0f})) // Adjusting the pos because it was originally center of its COM.
            *                                                                                                    // Also adding the tail's offset.
            glm::scale(glm::mat4(1.0f), head_scale)
        );

        head_normal_model = glm::transpose(glm::inverse(head_model));

        tail_model = (
            glm::translate(glm::mat4(1.0f), target_body->pos + (target_body->radius) * to)
            *
            rotation
            *
            glm::translate(glm::mat4(1.0f), glm::vec3({0.0f, 0.5f * tail_scale.y * tail_length, 0.0f})) // Adjusting the pos because it was originally center of its COM.
            *
            glm::scale(glm::mat4(1.0f), tail_scale * glm::vec3({1.0f, tail_length, 1.0f}))
        );

        tail_normal_model = glm::transpose(glm::inverse(tail_model));
    }
}