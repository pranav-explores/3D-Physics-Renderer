#include "Physics.hpp"
#include "Body.hpp"
#include <glm/glm.hpp>
#include <vector>
#include <cmath>
#include <iostream>



// World Settings
float G = 25.0e4f;
// float G = 6.671e-11;
glm::vec3 world_acc = {0.0f, 0.0f, 0.0f};
float restitution = 1.0f;



// Updating pos, vel and acc of the Bodies.

void UpdatePosVelAcc(std::vector<Body>& Bodies, float dt) {
    for (int  i = 0; i < Bodies.size(); i++) {
        Body& body1 = Bodies[i];

        body1.vel += (body1.acc + world_acc) * dt;

        body1.pos += body1.vel * dt;

        body1.acc = {0.0f, 0.0f, 0.0f};
    }
}

// Checking boundary collisions.

void UpdateBoundaryCollisions(std::vector<Body>& Bodies, unsigned int width, unsigned int height) {
    for (int i = 0; i < Bodies.size(); i++) {
        Body& body1 = Bodies[i];

        if (body1.pos.x < body1.radius) {
            body1.vel.x = -body1.vel.x * restitution;
            body1.pos.x = body1.radius;
        }
        if (body1.pos.x > width - body1.radius) {
            body1.vel.x = -body1.vel.x * restitution;
            body1.pos.x = width - body1.radius;        
        }
        if (body1.pos.y < body1.radius) {
            body1.vel.y = -body1.vel.y * restitution;
            body1.pos.y = body1.radius;
        }
        if (body1.pos.y > height - body1.radius) {
            body1.vel.y = -body1.vel.y * restitution;
            body1.pos.y = height - body1.radius;
        }
    }
}

// Updating object-object gravity.

void UpdateObjObjGravity(std::vector<Body>& Bodies) {

    for (int i = 0; i < Bodies.size(); i++) {
        Body& body1 = Bodies[i];

        for (int j = i + 1; j < Bodies.size(); j++) {
            Body& body2 = Bodies[j];

            float delta_x = body1.pos.x - body2.pos.x;
            float delta_y = body1.pos.y - body2.pos.y;
            float delta_z = body1.pos.z - body2.pos.z;

            float distance = std::sqrt(delta_x * delta_x + delta_y * delta_y + delta_z * delta_z);

            if (distance != 0) {
                glm::vec3 normal = {delta_x / distance, delta_y / distance, delta_z / distance};

                body1.acc += -(G * body2.mass) / (distance * distance) * normal;
                body2.acc += (G * body1.mass) / (distance * distance) * normal;
            }
        }
    }
}

// Checking object-object collisions.

void UpdateObjObjCollisions(std::vector<Body>& Bodies) {
    for (int i = 0; i < Bodies.size(); i++) {
        Body& body1 = Bodies[i];

        for (int j = i + 1; j < Bodies.size(); j++) {
            Body& body2 = Bodies[j];

            float delta_x = body1.pos.x - body2.pos.x;
            float delta_y = body1.pos.y - body2.pos.y;
            float delta_z = body1.pos.z - body2.pos.z;

            float distance = std::sqrt(delta_x * delta_x + delta_y * delta_y + delta_z * delta_z);

            float overlap = body1.radius + body2.radius - distance; // Positional correction.

            if ((distance != 0) and (overlap > 0)) {
                glm::vec3 normal = {delta_x / distance, delta_y / distance, delta_z / distance};

                float body1_norm_vel_i = glm::dot(body1.vel, normal);
                float body2_norm_vel_i = glm::dot(body2.vel, normal);
                float rel_norm_vel = body1_norm_vel_i - body2_norm_vel_i;

                // body1.pos += -(distance - body1.radius - body2.radius) * (body1_norm_vel_i / rel_norm_vel) * normal;
                // body2.pos += -(distance - body1.radius - body2.radius) * (body2_norm_vel_i / rel_norm_vel) * normal;

                body1.pos += (overlap / 2.0f) * (body2.mass / (body1.mass + body2.mass)) * normal;
                body2.pos += -(overlap / 2.0f) * (body1.mass / (body1.mass + body2.mass)) * normal;

                if (rel_norm_vel < 0) { // To prevent multiple additions by modifying velocities only when they are moving towards each other.
                    float body1_norm_vel_f = (
                        ((body1.mass - restitution * body2.mass) / (body1.mass + body2.mass)) * body1_norm_vel_i
                        +
                        (((1 + restitution) * body2.mass) / (body1.mass + body2.mass)) * body2_norm_vel_i
                    );
                    float body2_norm_vel_f = (
                        ((body2.mass - restitution * body1.mass) / (body2.mass + body1.mass)) * body2_norm_vel_i
                        +
                        (((1 + restitution) * body1.mass) / (body2.mass + body1.mass)) * body1_norm_vel_i
                    );

                    body1.vel += (body1_norm_vel_f - body1_norm_vel_i) * normal;
                    body2.vel += (body2_norm_vel_f - body2_norm_vel_i) * normal;
                }
            }
        }
    }
}

// Checking if the sum of their kinetic energies stays constant, provided there is no gravity.

void CheckTotalEnergy(std::vector<Body>& Bodies) {
    float TotalKE = 0.0f;
    float TotalPE = 0.0f;

    for (int i = 0; i < Bodies.size(); i++) {
        const Body& body1 = Bodies[i];
        TotalKE += 0.5f * (body1.mass) * (body1.vel.x * body1.vel.x + body1.vel.y * body1.vel.y + body1.vel.z * body1.vel.z);

        for (int j = i + 1; j < Bodies.size(); j++) {
            const Body& body2 = Bodies[j];

            float delta_x = body1.pos.x - body2.pos.x;
            float delta_y = body1.pos.y - body2.pos.y;
            float delta_z = body1.pos.z - body2.pos.z;

            float distance = std::sqrt(delta_x * delta_x + delta_y * delta_y + delta_z * delta_z);

            TotalPE += -(G * body1.mass * body2.mass) / distance;
        }
    }
    float TotalEnergy = TotalKE + TotalPE;

    std::cout << "Total Energy: " << TotalEnergy << " PE: " << TotalPE << " KE: " << TotalKE << "\n";
}