#pragma once

#include<glm/glm.hpp>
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

        float cam_speed;
        float mouse_sensitivity;
        float fov;
        float near_plane;
        float far_plane;
        float aspect_ratio;
        sf::Vector2i prev_mouse_pos; // Variable used for camera's orientation.



        Camera(
            unsigned int width,
            unsigned int height,
            glm::vec3 pos = {0.0f, 0.0f, 5.0f}, 
            glm::vec3 up = {0.0f, 1.0f, 0.0f},
            float yaw = -90.0f,
            float pitch = 0.0f
        );

        void MoveForward(float dt);

        void MoveLeft(float dt);

        void MoveBackward(float dt);

        void MoveRight(float dt);

        void MoveUp(float dt);

        void MoveDown(float dt);

        void Rotate();

        void CheckInput(float dt);

        void UpdateViewMatrix();

        void UpdateProjMatrix();
};