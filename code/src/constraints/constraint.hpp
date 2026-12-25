#pragma once

#include "physics/pointmass.hpp"
#include <glm/ext/vector_float3.hpp>
#include <vector>

class Constraint
{
protected:
    std::size_t cardinality = 0;
    virtual float C(const std::vector<PointMass> &p) = 0;
    std::vector<unsigned int> I;
    float K = 0.0f;
    bool inequality = false;
    
    explicit Constraint(float K = 0.0f, bool inequality = false) : K(K), inequality(inequality) {}

public:
    virtual ~Constraint() = default;

    const std::vector<unsigned int>& GetIndices() const;
    std::size_t GetCardinality() const;

    virtual void ProjectConstraint(std::vector<PointMass> &vertices, int n) = 0;
};
