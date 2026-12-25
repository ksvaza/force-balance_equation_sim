#include "geometry/ray.hpp"
#include <glm/ext/quaternion_geometric.hpp>
#include <optional>

Ray::Ray(glm::vec3 pos)
{
    this->pos = pos;
}

std::optional<glm::vec3> Ray::Intersects(std::array<glm::vec3, 3> triangle)
{
    glm::vec3 a = triangle[0];
    glm::vec3 b = triangle[1];
    glm::vec3 c = triangle[2];
    glm::vec3 p = pos;

    glm::vec3 n = glm::normalize(glm::cross(c - a, b - a));

    if // winding order
    (
        (glm::dot(n, glm::cross(b - a, p - a)) > 0.0f) &&
        (glm::dot(n, glm::cross(c - b, p - b)) > 0.0f) &&
        (glm::dot(n, glm::cross(a - c, p - c)) > 0.0f)
    )
    return pos;

    else if // other winding order
    (
        (glm::dot(n, glm::cross(b - a, p - a)) < 0.0f) &&
        (glm::dot(n, glm::cross(c - b, p - b)) < 0.0f) &&
        (glm::dot(n, glm::cross(a - c, p - c)) < 0.0f)
    )
    return pos;

    else return std::nullopt;
}
