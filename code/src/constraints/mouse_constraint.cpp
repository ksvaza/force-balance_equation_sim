#include "constraints/mouse_constraint.hpp"
#include "physics/pointmass.hpp"
#include <glm/geometric.hpp>

float MouseConstraint::C(const std::vector<PointMass> &p)
{
    if (I.size() != cardinality) return 0.0f;

    return glm::distance(p[I[0]].p, mousePos) - d;
}

MouseConstraint::MouseConstraint(const std::vector<unsigned int> &I, float d, float K)
{
    cardinality = 1;
    if (I.size() != cardinality) return;
    this->I = I;
    this->K = K;
    inequality = false;

    this->d = d;
}

MouseConstraint::MouseConstraint(float K)
{
    cardinality = 1;
    I.resize(cardinality);
    this->K = K;
    inequality = false;
}

bool MouseConstraint::IsActive()
{
    return active;
}

void MouseConstraint::Activate(std::vector<PointMass> &vertices, unsigned int i)
{
    d = glm::distance(mousePos, vertices[i].p);
    I[0] = i;
    active = true;
}

void MouseConstraint::Deactivate()
{
    active = false;
}

void MouseConstraint::UpdateMousePosition(glm::vec3 mousePos)
{
    this->mousePos = mousePos;
}

void MouseConstraint::ProjectConstraint(std::vector<PointMass> &vertices, int n)
{
    if (!active || (I.size() != cardinality)) return;
    
    PointMass &p1 = vertices[I[0]];
    float w1 = p1.GetInverseMass();
    float w2 = 0;
    if (!(w1 + w2)) return;

    glm::vec3 dir = (p1.p != mousePos) ? glm::normalize(p1.p - mousePos) : glm::vec3(1.0f, 0.0f, 0.0f);
    float ws = 1.0f / (w1 + w2);

    glm::vec3 dp1 = -w1 * ws * C(vertices) * dir;
    
    float k_prim = 1.0f - pow(1.0f - K, 1.0f / n);

    p1.p += dp1 * k_prim;
}
