#pragma once

#include <glm/glm.hpp>

struct BoundingBox {
    glm::vec3 boundingBoxB = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 boundingBoxT = glm::vec3(0.0f, 0.0f, 0.0f);

    void Create(glm::vec3 centre, glm::vec3 size);
};
