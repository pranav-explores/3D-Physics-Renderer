#include "Camera.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <SFML/Window.hpp>
#include <cmath>



// Making a camera class to use keyboard and mouse for camera movements.

Camera::Camera(
    unsigned int width,
    unsigned int height,
    glm::vec3 pos,
    glm::vec3 up,
    float yaw,
    float pitch
):
    prev_mouse_pos({int(width / 2), int(height / 2)}),
    pos(pos),
    up(up),
    view(1.0f),
    proj(1.0f),
    yaw(yaw),
    pitch(pitch),
    orbit_distance(0.0f),
    cam_speed(200.0f),
    mouse_sensitivity(0.1f),
    mouse_zoom_speed(5.0f),
    fov(45.0f),
    near_plane(0.1f),
    far_plane(1000.0f),
    aspect_ratio(float(width) / float(height)),
    animation_duration(0.5f),
    elapsed_animation_time(0.0f),
    prev_cam_pos(0.0f) {
    Rotate();
    UpdateViewMatrix();
    UpdateProjMatrix();
}

void Camera::MoveForward(float dt) {
    pos += glm::normalize(glm::vec3{front.x, 0.0f, front.z}) * cam_speed * dt;
}

void Camera::MoveLeft(float dt) {
    pos += -glm::normalize(glm::cross(glm::vec3{front.x, 0.0f, front.z}, up)) * cam_speed * dt;
}

void Camera::MoveBackward(float dt) {
    pos += -glm::normalize(glm::vec3{front.x, 0.0f, front.z}) * cam_speed * dt;
}

void Camera::MoveRight(float dt) {
    pos += glm::normalize(glm::cross(glm::vec3{front.x, 0.0f, front.z}, up)) * cam_speed * dt;
}

void Camera::MoveUp(float dt) {
    pos += up * cam_speed * dt;
}

void Camera::MoveDown(float dt) {
    pos += -up * cam_speed * dt;
}

void Camera::Rotate() {
    pitch = glm::clamp(pitch, -89.9f, 89.9f);

    front.x = cos(glm::radians(pitch)) * sin(glm::radians(yaw));
    front.y = sin(glm::radians(pitch));
    front.z = cos(glm::radians(pitch)) * cos(glm::radians(yaw));
}

void Camera::CheckInput(const sf::WindowBase& window, float dt, bool can_move, bool can_rotate) {
    if (can_move == true) {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
            MoveForward(dt);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
            MoveLeft(dt);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
            MoveBackward(dt);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
            MoveRight(dt);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space)) {
            MoveUp(dt);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LAlt)) {
            MoveDown(dt);
        }
    }

    if (can_rotate == true) {
        if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Right)) {
                sf::Vector2i mouse_pos_change = sf::Mouse::getPosition(window) - prev_mouse_pos;
                yaw += -mouse_pos_change.x * mouse_sensitivity;
                pitch += -mouse_pos_change.y * mouse_sensitivity;

                Rotate();
        }
    }
    prev_mouse_pos = sf::Mouse::getPosition(window);
}

void Camera::UpdateViewMatrix() {
    view = glm::lookAt(pos, pos + front, up);
}

void Camera::UpdateProjMatrix() {
    proj = glm::perspective(glm::radians(fov), aspect_ratio, near_plane, far_plane);
}

void Camera::Orbital(const Body* selected_body, float delta_wheel, float dt) {
    if ((animation_duration != 0.0f) and (elapsed_animation_time < animation_duration)) { // Interpolating the gap.
        elapsed_animation_time += dt;

        orbit_distance = glm::clamp(orbit_distance, selected_body->radius + near_plane, far_plane);
        glm::vec3 target_pos = selected_body->pos - (orbit_distance) * front;

        float time_fraction = glm::clamp(elapsed_animation_time / animation_duration, 0.0f, 1.0f);
        float t = time_fraction * time_fraction * (3.0f - 2.0f * time_fraction);
        pos = prev_cam_pos + t * (target_pos - prev_cam_pos);
    }
    else { // Be able to control only after the animation is done.
        orbit_distance -= delta_wheel * mouse_zoom_speed;
        orbit_distance = glm::clamp(orbit_distance, selected_body->radius + near_plane, far_plane);
        pos = selected_body->pos - (orbit_distance) * front;
    }
}