#include "geometry/boundingbox.hpp"

bool BoundingBox::IsValid()
{
    return valid;
}

void BoundingBox::CreateCentre(glm::vec3 centre, glm::vec3 size)
{
    this->min = centre - size / glm::vec3(2.0f);
    this->max = centre + size / glm::vec3(2.0f);

    valid = true;
}

void BoundingBox::CreateMinMax(glm::vec3 min, glm::vec3 max)
{
    this->min = min;
    this->max = max;

    valid = true;
}

glm::vec3 BoundingBox::GetCentre()
{
    return (min + max) / glm::vec3(2.0f);
}
