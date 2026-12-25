#pragma once

#include <array>
#include <glm/ext/vector_float2.hpp>
#include <glm/ext/vector_float3.hpp>
#include <optional>

class Ray
{
public:
    glm::vec3 pos = glm::vec3(); // parallel to z axis    

    Ray() = default;
    explicit Ray(glm::vec3 pos);
    ~Ray() = default;

    std::optional<glm::vec3> Intersects(std::array<glm::vec3, 3> triangle);
};
