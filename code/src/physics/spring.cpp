#include "physics/spring.hpp"

#include "mesh/mesh.hpp"
#include "mesh/submesh.hpp"

#include <glm/ext/vector_float3.hpp>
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
    for (Submesh &s : submeshes)
    {        
        std::vector<Vertex> vs = s.GetVertices();
        if (vs.size() != 2) continue;

        if (!a && !b)
        {
            vs[0].position = glm::vec3();
            vs[1].position = glm::vec3();
        }
        else if (!a)
        {
            vs[0].position = b->x;
            vs[1].position = b->x;
        }
        else if (!b)
        {
            vs[0].position = a->x;
            vs[1].position = a->x;
        }
        else
        {
            vs[0].position = a->x;
            vs[1].position = b->x;
        }
        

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


void Spring::UnlinkPointA()
{
    if (this->a) {} // Inform the point?

    this->a = 0;
}
void Spring::UnlinkPointB()
{
    if (this->b) {} // Inform the point?

    this->b = 0;
}

bool Spring::IsPointALinked()
{
    return a != 0;
}

bool Spring::IsPointBLinked()
{
    return b != 0;
}

const PointMass& Spring::GetPointA()
{
    return *a;
}

const PointMass& Spring::GetPointB()
{
    return *b;
}

float Spring::GetLength()
{
    if (a && b) return glm::distance(a->x, b->x);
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
    if (!a || !b) return;

    float l = GetLength();
    if (l < 0.0f) return;

    float fs = stiffness * (l - restlen);
    glm::vec3 d = glm::normalize(b->x - a->x); // a --> b

    glm::vec3 g = b->v - a->v;

    float fd = damping * glm::dot(g, d);


    if (!a->IsFixed()) a->f_ext += d * (fs + fd);
    if (!b->IsFixed()) b->f_ext -= d * (fs + fd);

    return; // bet es hz tbf
}
