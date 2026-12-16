#include "world.hpp"

PointMass::PointMass(glm::vec3 position)
{
    this->position = position;
}

PointMass::PointMass(glm::vec3 position, float mass)
{
    this->position = position;
    this->mass = mass;
}
