#include "spring.hpp"

#include "mesh.hpp"
#include "submesh.hpp"

#include <glm/geometric.hpp>
#include <vector>

Spring::Spring(float restlen)
{
    this->restlen = restlen;
}

Spring::Spring(float restlen, float stiffness)
{
    this->restlen = restlen;
    this->stiffness = stiffness;
}

Spring::Spring(float restlen, float stiffness, float damping)
{
    this->restlen = restlen;
    this->stiffness = stiffness;
    this->damping = damping;
}

Spring::Spring(PointMass &a, PointMass &b)
{
    LinkPointA(a);
    LinkPointB(b);
}

Spring::Spring(PointMass &a, PointMass &b, float restlen) : Spring(a, b)
{
    this->restlen = restlen;
}

Spring::Spring(PointMass &a, PointMass &b, float restlen, float stiffness) : Spring(a, b)
{
    this->restlen = restlen;
    this->stiffness = stiffness;
}

Spring::Spring(PointMass &a, PointMass &b, float restlen, float stiffness, float damping) : Spring(a, b)
{
    this->restlen = restlen;
    this->stiffness = stiffness;
    this->damping = damping;
}

void Spring::UpdateSubmeshes()
{
    if (!a || !b) return;
    for (Submesh &s : submeshes)
    {        
        std::vector<Vertex> vs = s.GetVertices();
        if (vs.size() != 2) continue;

        vs[0].position = a->position;
        vs[1].position = b->position;

        s.UpdateVertices(vs);
    }
}

void Spring::LinkPointA(PointMass &a)
{
    if (this->a) {} // Inform the point?

    this->a = &a;
}

void Spring::LinkPointB(PointMass &b)
{
    if (this->b) {} // Inform the point?

    this->b = &b;
}

const PointMass& Spring::PointA()
{
    return *a;
}

const PointMass& Spring::PointB()
{
    return *b;
}

float Spring::GetLength()
{
    if (a && b) return glm::distance(a->position, b->position);
    return -1.0f; 
}

float Spring::GetRestingLength()
{
    return restlen;
}

float Spring::GetDamping()
{
    return damping;
}

float Spring::GetStiffness()
{
    return stiffness;
}

void Spring::ApplyForces()
{
    float l = GetLength();
    if (l < 0.0f) return;

    float f = stiffness * (l - restlen);
    glm::vec3 d = glm::normalize(b->position - a->position); // a --> b


    // is ts s?
    if (b->fixed) a->force += d * glm::vec3(f);
    if (a->fixed) b->force -= d * glm::vec3(f);
    else
    {
        a->force += d * glm::vec3(f / 2.0f);
        b->force -= d * glm::vec3(f / 2.0f);
    }

    return; // bet es hz tbf
}
