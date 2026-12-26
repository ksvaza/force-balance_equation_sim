#pragma once

#include "graphics/camera.hpp"

#include <array>
#include <glm/ext/vector_float2.hpp>
#include <glm/ext/vector_float3.hpp>
#include <optional>

class Ray
{
public:
    glm::vec3 origin = glm::vec3();
    glm::vec3 direction = glm::vec3();    

    Ray() = default;
    Ray(glm::vec3 origin, glm::vec3 direction);
    ~Ray() = default;

    std::optional<glm::vec3> IntersectsTriangle(std::array<glm::vec3, 3> triangle);
    std::optional<glm::vec3> IntersectsPlane(glm::vec3 point, glm::vec3 normal);

    static Ray MouseRay(glm::vec2 ndc, Camera &camera);
};
