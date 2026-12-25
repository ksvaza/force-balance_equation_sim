#pragma once

#include <glm/ext/vector_float2.hpp>

class Ray
{
public:
    glm::vec2 pos = glm::vec2(); // parallel to z axis    

    Ray() = default;
    explicit Ray(glm::vec2 pos);
    ~Ray() = default;
};
