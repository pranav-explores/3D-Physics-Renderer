#pragma once

#include "Body.hpp"
#include <glm/glm.hpp>
#include <SFML/Window.hpp>



// Making a camera class to use keyboard and mouse for camera movements.

class Camera {
    public:
        glm::vec3 pos;
        glm::vec3 front;
        glm::vec3 up;
        glm::mat4 view;
        glm::mat4 proj;
        
        float yaw;
        float pitch;
        float orbit_distance;

        float cam_speed;
        float mouse_sensitivity;
        float mouse_zoom_speed;
        float fov;
        float near_plane;
        float far_plane;
        float aspect_ratio;
        sf::Vector2i prev_mouse_pos; // Variable used for camera's orientation.

        float animation_duration;
        float elapsed_animation_time;
        glm::vec3 prev_cam_pos;



        Camera(
            unsigned int width,
            unsigned int height,
            glm::vec3 pos = {0.0f, 0.0f, 5.0f}, 
            glm::vec3 up = {0.0f, 1.0f, 0.0f},
            float yaw = 180.0f,
            float pitch = 0.0f
        );

        void MoveForward(float dt);

        void MoveLeft(float dt);

        void MoveBackward(float dt);

        void MoveRight(float dt);

        void MoveUp(float dt);

        void MoveDown(float dt);

        void Rotate();

        void CheckInput(const sf::WindowBase& window, float dt, bool can_move = true, bool can_rotate = true);

        void UpdateViewMatrix();

        void UpdateProjMatrix();

        void Orbital(const Body* selected_body, float delta_wheel, float dt);
};