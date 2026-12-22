#include "pointmass.hpp"

#include <glm/geometric.hpp>
#include <stdio.h>

PointMass::PointMass(bool fixed)
{
    this->fixed = fixed;
}

PointMass::PointMass(glm::vec3 position)
{
    this->position = position;
}

PointMass::PointMass(glm::vec3 position, bool fixed)
{
    this->position = position;
    this->fixed = fixed;
}

PointMass::PointMass(glm::vec3 position, float mass)
{
    this->position = position;
    this->mass = mass;
}

PointMass::PointMass(glm::vec3 position, float mass, bool fixed)
{
    this->position = position;
    this->mass = mass;
    this->fixed = fixed;
}

void PointMass::UpdateSubmeshes()
{
    for (Submesh& s : submeshes) s.MoveTo(position);
}

void PointMass::StepPosition(float dt)
{
    // symplectic Oiler method
    // ----------------------------------------------------------------
    // source = https://en.wikipedia.org/wiki/Semi-implicit_Euler_method

    if (fixed) return;

    glm::vec3 a = force / glm::vec3(mass);
    velocity += a * glm::vec3(dt);
    position += velocity * glm::vec3(dt);
    velocity *= 0.98;

    force = glm::vec3(0.0f);


    // ----------------------------------------------------------------
    // next https://en.wikipedia.org/wiki/Verlet_integration
}

bool PointMass::CheckCollision(Ray &ray)
{
    glm::vec3 m = glm::vec3(ray.pos, 0.0f);
    return
        ((position.x + radius) >= m.x) && (m.x >= (position.x - radius)) &&
        ((position.y + radius) >= m.y) && (m.y >= (position.y - radius)) &&
        glm::distance(m, position) <= radius
    ;
}

void PointMass::Print()
{
    printf("\nPoint (mass=%f, charge=%f, fixed=%s, radius=%f) \n", mass, charge, fixed ? "true" : "false", radius);
    printf("\tpos=(%f, %f, %f)\n", position.x, position.y, position.z);
    printf("\tvel=(%f, %f, %f)\n", velocity.x, velocity.y, velocity.z);
    printf("\tfor=(%f, %f, %f)\n", force.x, force.y, force.z);
}
