#pragma once

#include <glm/glm.hpp>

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
    float radius = 0.1f;

    PointMass() = default;
    explicit PointMass(bool fixed);
    PointMass(bool fixed, float radius);
    explicit PointMass(glm::vec3 position);
    PointMass(glm::vec3 position, bool fixed);
    PointMass(glm::vec3 position, float mass);
    PointMass(glm::vec3 position, float mass, bool fixed);

    float GetMass();
    void SetMass(float mass);
    float GetInverseMass();

    bool IsFixed();
    void Fix();

    void ResetForce();
    void UpdateVelocity(float dt);
    void UpdateEstimatedPosition(float dt);
    void UpdatePosition(float dt);

    void Print();
};
