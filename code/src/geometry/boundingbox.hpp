#pragma once

#include <glm/glm.hpp>

class BoundingBox
{
private:
    bool valid = false;
public:
    glm::vec3 min = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 max = glm::vec3(0.0f, 0.0f, 0.0f);

    BoundingBox() = default;
    ~BoundingBox() = default;

    bool IsValid();

    void CreateCentre(glm::vec3 centre, glm::vec3 size);
    void CreateMinMax(glm::vec3 min, glm::vec3 max);

    glm::vec3 GetCentre();
};
