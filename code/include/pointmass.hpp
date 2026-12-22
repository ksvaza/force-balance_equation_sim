#pragma once

#include <glm/glm.hpp>
#include <vector>

#include "boundingbox.hpp"
#include "submesh.hpp"
#include "ray.hpp"

class PointMass
{
public:
    glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 velocity = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 force = glm::vec3(0.0f, 0.0f, 0.0f);

    float mass = 0.0f;
    float charge = 0.0f;
    bool fixed = false;
    const float radius = 0.1f;

    BoundingBox boundingbox = BoundingBox();

    std::vector<Submesh> submeshes;

    PointMass() = default;
    explicit PointMass(bool fixed);
    PointMass(bool fixed, float radius) : fixed(fixed), radius(radius) {} 
    explicit PointMass(glm::vec3 position);
    PointMass(glm::vec3 position, bool fixed);
    PointMass(glm::vec3 position, float mass);
    PointMass(glm::vec3 position, float mass, bool fixed);

    void UpdateSubmeshes();

    void StepPosition(float dt);

    bool CheckCollision(Ray &ray);

    void Print();
};
