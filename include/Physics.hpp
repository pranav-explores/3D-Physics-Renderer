#pragma once

#include "Body.hpp"
#include "glm/glm.hpp"
#include <vector>



extern float G;
extern glm::vec3 world_acc;
extern float restitution;
extern float coeff_friction_max;

void UpdatePosVelAcc(std::vector<Body>& Bodies, float dt);

void UpdateBoundaryCollisions(std::vector<Body>& Bodies, unsigned int width, unsigned int height);

void UpdateObjObjGravity(std::vector<Body>& Bodies);

void UpdateObjObjCollisions(std::vector<Body>& Bodies);

float GetTotalKE(std::vector<Body>& Bodies);

float GetTotalPE(std::vector<Body>& Bodies);

float GetTotalEnergy(float TotalKE, float TotalPE);