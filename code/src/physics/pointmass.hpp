#pragma once

#include <glm/glm.hpp>
#include <vector>

#include "geometry/boundingbox.hpp"
#include "mesh/submesh.hpp"
#include "geometry/ray.hpp"

class PointMass
{
public:
    glm::vec3 x = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 p = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 v = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 f_ext = glm::vec3(0.0f, 0.0f, 0.0f);

private:
    float mass = 1.0f;
    float w = 1.0f / mass;
public:
    float charge = 0.0f;
    bool fixed = false;
    float radius = 0.1f;

    BoundingBox boundingbox = BoundingBox();

    std::vector<Submesh> submeshes;

    PointMass() = default;
    explicit PointMass(bool fixed);
    PointMass(bool fixed, float radius) : fixed(fixed), radius(radius) {} 
    explicit PointMass(glm::vec3 position);
    PointMass(glm::vec3 position, bool fixed);
    PointMass(glm::vec3 position, float mass);
    PointMass(glm::vec3 position, float mass, bool fixed);

    float GetMass();
    void SetMass(float mass);
    float GetInverseMass();

    void UpdateSubmeshes();

    void ResetForce();
    void UpdateVelocity(float dt);
    void UpdateEstimatedPosition(float dt);
    void UpdatePosition(float dt);
    void StepPosition(float dt); // deprecated

    bool CheckCollision(Ray &ray);

    void Print();
};
