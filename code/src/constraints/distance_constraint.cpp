#include "constraints/distance_constraint.hpp"
#include "physics/pointmass.hpp"
#include <glm/geometric.hpp>

float DistanceConstraint::C(const std::vector<PointMass> &p)
{
    if (I.size() != cardinality) return 0.0f;

    return glm::distance(p[I[0]].p, p[I[1]].p) - d;
}

DistanceConstraint::DistanceConstraint(const std::vector<unsigned int> &I, float d, float K)
{
    cardinality = 2;
    if (I.size() != cardinality) return;
    this->I = I;
    this->K = K;
    inequality = false;

    this->d = d;
}

void DistanceConstraint::ProjectConstraint(std::vector<PointMass> &vertices, int n)
{
    if (I.size() != cardinality) return;
    
    PointMass &p1 = vertices[I[0]];
    PointMass &p2 = vertices[I[1]];
    float w1 = p1.GetInverseMass();
    float w2 = p2.GetInverseMass();
    if (!(w1 + w2)) return;

    glm::vec3 dir = (p1.p != p2.p) ? glm::normalize(p1.p - p2.p) : glm::vec3(1.0f, 0.0f, 0.0f);
    float ws = 1.0f / (w1 + w2);

    glm::vec3 dp1 = -w1 * ws * C(vertices) * dir;
    glm::vec3 dp2 = +w2 * ws * C(vertices) * dir;
    
    float k_prim = 1.0f - pow(1.0f - K, 1.0f / n);

    p1.p += dp1 * k_prim;
    p2.p += dp2 * k_prim;
}
