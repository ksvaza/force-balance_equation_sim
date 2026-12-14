#include "general.hpp"
#include <cmath>
#include <glm/detail/qualifier.hpp>


void PointMass::New(glm::vec3 pos, float mass)
{
    this->mass = mass;
    this->position = pos;
}

void BoundingBox::Create(glm::vec3 centre, glm::vec3 size)
{
    this->boundingBoxB = centre - size / glm::vec3(2.0f);
    this->boundingBoxT = centre + size / glm::vec3(2.0f);
}

void World::InitDefault()
{
    PointMass a, b, c, d;
    a.New(glm::vec3(0.0f, 0.0f, 0.0f), 1.0f);
    b.New(glm::vec3(-sqrt(3), 0.5f, 0.0f), 1.0f);
    c.New(glm::vec3(sqrt(3), 0.5f, 0.0f), 1.0f);
    d.New(glm::vec3(0.0f, -1.0f, 0.0f), 1.0f);

    points.push_back(a);
    points.push_back(b);
    points.push_back(c);
    points.push_back(d);

    bounds.Create(glm::vec3(0.0f), glm::vec3(5.0f, 3.0f, 0.0f));
}

void World::BoundPoint(PointMass &p)
{
    if (p.position.x > bounds.boundingBoxT.x) p.position.x = bounds.boundingBoxT.x;
    if (p.position.x < bounds.boundingBoxB.x) p.position.x = bounds.boundingBoxB.x;

    if (p.position.y > bounds.boundingBoxT.y) p.position.y = bounds.boundingBoxT.y;
    if (p.position.y < bounds.boundingBoxB.y) p.position.y = bounds.boundingBoxB.y;

    if (p.position.z > bounds.boundingBoxT.z) p.position.z = bounds.boundingBoxT.z;
    if (p.position.z < bounds.boundingBoxB.z) p.position.z = bounds.boundingBoxB.z;
}

void World::PhysicsUpdate(float deltaTime)
{
    for (PointMass p : points)
    {
        BoundPoint(p);
    }
}

void World::Draw()
{
    
}
