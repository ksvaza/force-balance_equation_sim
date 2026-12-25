#pragma once

#include "constraints/constraint.hpp"
#include <glm/ext/vector_float3.hpp>
#include <vector>

class MouseConstraint : public Constraint
{
private:
    bool active = false;
    glm::vec3 mousePos = glm::vec3();
    float d = 0.0f;
    float C(const std::vector<PointMass> &p) override;
public:
    explicit MouseConstraint(const std::vector<unsigned int> &I, float d = 0.0f, float K = 1.0f);
    explicit MouseConstraint(float K = 1.0f);

    bool IsActive();
    void Activate(std::vector<PointMass> &vertices, unsigned int i);
    void Deactivate();

    void UpdateMousePosition(glm::vec3 mousePos);

    void ProjectConstraint(std::vector<PointMass> &vertices, int n) override;
};
