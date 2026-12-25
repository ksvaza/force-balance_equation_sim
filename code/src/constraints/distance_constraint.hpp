#pragma once

#include "constraints/constraint.hpp"
#include <vector>

class DistanceConstraint : public Constraint
{
private:
    float d = 0.0f;
    float C(const std::vector<PointMass> &p) override;
public:
    explicit DistanceConstraint(const std::vector<unsigned int> &I, float d = 0.0f, float K = 1.0f);

    void ProjectConstraint(std::vector<PointMass> &vertices, int n) override;
};
