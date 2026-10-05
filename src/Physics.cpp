#include "Physics.hpp"
#include "Body.hpp"
#include <glm/glm.hpp>
#include <vector>
#include <cmath>
#include <iostream>



// World Settings

// float G = 6.671e-11;
glm::vec3 world_acc = {0.0f, 0.0f, 0.0f};
float G = 25.0e4f;
float restitution = 1.0f;
float coeff_friction_max = 0.0f;



// Updating pos, vel and acc of the Bodies.

void UpdatePosVelAcc(std::vector<Body>& Bodies, float dt) {
    for (int  i = 0; i < Bodies.size(); i++) {
        Body& body1 = Bodies[i];

        body1.vel += (body1.acc + world_acc) * dt;

        body1.pos += body1.vel * dt;

        body1.acc = {0.0f, 0.0f, 0.0f};

        body1.ang_vel += body1.ang_acc * dt;

        float d_theta = glm::length(body1.ang_vel) * dt; // In radians.

        if (d_theta != 0.0f) {
            glm::vec3 axis = glm::normalize(body1.ang_vel);

            body1.orientation = glm::quat(glm::cos(1.0f / 2.0f * d_theta), axis * glm::sin(1.0f / 2.0f * d_theta)) * body1.orientation;
        }

        body1.ang_acc = {0.0f, 0.0f, 0.0f};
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

            float distance = glm::length(body1.pos - body2.pos);

            if (distance != 0) {
                glm::vec3 normal = glm::normalize(body1.pos - body2.pos);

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

            float distance = glm::length(body1.pos - body2.pos);

            float overlap = body1.radius + body2.radius - distance;

            if ((distance != 0) and (overlap > 0)) { // Avoiding division by 0 and checking for overlap, i.e positive.
                glm::vec3 normal = glm::normalize(body1.pos - body2.pos);

                // Positional Correction

                body1.pos += (overlap / 2.0f) * (body2.mass / (body1.mass + body2.mass)) * normal;
                body2.pos += -(overlap / 2.0f) * (body1.mass / (body1.mass + body2.mass)) * normal;

                // Normal Response

                glm::vec3 body1_norm_vel_i = glm::dot(body1.vel, normal) * normal;
                glm::vec3 body2_norm_vel_i = glm::dot(body2.vel, normal) * normal;

                glm::vec3 rel_norm_vel_i = body1_norm_vel_i - body2_norm_vel_i;

                if (glm::dot(rel_norm_vel_i, normal) < 0) { // Update only if they are moving towards each other.

                    glm::vec3 body1_norm_vel_f = (
                        ((body1.mass - restitution * body2.mass) / (body1.mass + body2.mass)) * body1_norm_vel_i
                        +
                        (((1 + restitution) * body2.mass) / (body1.mass + body2.mass)) * body2_norm_vel_i
                    );
                    glm::vec3 body2_norm_vel_f = (
                        ((body2.mass - restitution * body1.mass) / (body2.mass + body1.mass)) * body2_norm_vel_i
                        +
                        (((1 + restitution) * body1.mass) / (body2.mass + body1.mass)) * body1_norm_vel_i
                    );

                    // Tangential Response

                    glm::vec3 body1_r = -body1.radius * normal;
                    glm::vec3 body2_r = body2.radius * normal;

                    glm::vec3 body1_tang_vel_i = body1.vel - body1_norm_vel_i;
                    glm::vec3 body2_tang_vel_i = body2.vel - body2_norm_vel_i;

                    glm::vec3 rel_poi_tang_vel_i = body1_tang_vel_i + glm::cross(body1.ang_vel, body1_r) - (body2_tang_vel_i + glm::cross(body2.ang_vel, body2_r)); // At the contact point.

                    glm::vec3 body1_tang_vel_f = body1_tang_vel_i;
                    glm::vec3 body2_tang_vel_f = body2_tang_vel_i;

                    glm::vec3 body1_ang_vel_f = body1.ang_vel;
                    glm::vec3 body2_ang_vel_f = body2.ang_vel;
                    
                    if (glm::length(rel_poi_tang_vel_i) != 0) { // Avoiding division by 0.
                        glm::vec3 common_tangent = glm::normalize(rel_poi_tang_vel_i);

                        // To make the object stop rather than overshoot when friction is less than max can be done by calculating
                        // the necessary mu value to make their final relative point of contact tangential velocity equal to 0.
                        // That can be done by solving for mu in rel_poi_tang_vel_f = 0, which will be
                        // v1f + glm::cross(w1f, r1) - v2f + glm::cross(w2f, r2),
                        // i.e
                        //  body1_tang_vel_i - mu * (body1_norm_vel_change) + glm::cross(body1_ang_vel_f, body1_r)
                        // -
                        // (body2_tang_vel_i + mu * (body2_norm_vel_change) + glm::cross(body2_ang_vel_f, body2_r))
                        // =
                        // 0

                        float coeff_friction_adjustable = (
                            (glm::length(rel_poi_tang_vel_i))
                            /
                            (glm::length(body1_norm_vel_f - body1_norm_vel_i)
                            +
                            glm::length(glm::cross(glm::cross(body1_r, body1_norm_vel_f - body1_norm_vel_i) * body1.mass / body1.moment_of_inertia, body1_r))
                            +
                            glm::length(body2_norm_vel_f - body2_norm_vel_i)
                            +
                            glm::length(glm::cross(glm::cross(body2_r, body2_norm_vel_f - body2_norm_vel_i) * body2.mass / body2.moment_of_inertia, body2_r))
                        ) // Division by 0 won't happen if objects collide in the first place.
                        );

                        float coeff_friction_effective = glm::min(coeff_friction_max, coeff_friction_adjustable);

                        body1_tang_vel_f = body1_tang_vel_i - coeff_friction_effective * (glm::length(body1_norm_vel_f - body1_norm_vel_i)) * common_tangent;
                        body2_tang_vel_f = body2_tang_vel_i + coeff_friction_effective * (glm::length(body2_norm_vel_f - body2_norm_vel_i)) * common_tangent;

                        body1_ang_vel_f = body1.ang_vel + glm::cross(body1_r, body1_tang_vel_f - body1_tang_vel_i) * body1.mass / body1.moment_of_inertia;
                        body2_ang_vel_f = body2.ang_vel + glm::cross(body2_r, body2_tang_vel_f - body2_tang_vel_i) * body2.mass / body2.moment_of_inertia;
                    }

                    

                    // Update velocities

                    body1.vel = body1_norm_vel_f + body1_tang_vel_f;
                    body2.vel = body2_norm_vel_f + body2_tang_vel_f;

                    body1.ang_vel = body1_ang_vel_f;
                    body2.ang_vel = body2_ang_vel_f;
                }
            }
        }
    }
}

// Checking if the sum of their kinetic energies and potential energies stays constant.

float GetTotalKE(std::vector<Body>& Bodies) {
    float TotalKE = 0.0f;

    for (int i = 0; i < Bodies.size(); i++) {
        const Body& body1 = Bodies[i];
        TotalKE += 0.5f * (body1.mass) * (body1.vel.x * body1.vel.x + body1.vel.y * body1.vel.y + body1.vel.z * body1.vel.z); // Translational
        TotalKE += 0.5f * (body1.moment_of_inertia) * (body1.ang_vel.x * body1.ang_vel.x + body1.ang_vel.y * body1.ang_vel.y + body1.ang_vel.z * body1.ang_vel.z); // Rotational
    }

    return TotalKE;
}

float GetTotalPE(std::vector<Body>& Bodies) {
    float TotalPE = 0.0f;

    for (int i = 0; i < Bodies.size(); i++) {
        const Body& body1 = Bodies[i];

        for (int j = i + 1; j < Bodies.size(); j++) {
            const Body& body2 = Bodies[j];

            float distance = glm::length(body1.pos - body2.pos);

            TotalPE += -(G * body1.mass * body2.mass) / distance;
        }
    }

    return TotalPE;
}

float GetTotalEnergy(float TotalKE, float TotalPE) {
    return TotalKE + TotalPE;
}