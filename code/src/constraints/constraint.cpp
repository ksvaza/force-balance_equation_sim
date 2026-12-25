#include "constraints/constraint.hpp"

const std::vector<unsigned int>& Constraint::GetIndices() const
{
    return I;
}

std::size_t Constraint::GetCardinality() const
{
    return cardinality;
}
