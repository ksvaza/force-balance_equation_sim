#include "geometry/ray.hpp"

#include <glm/ext/matrix_float4x4.hpp>
#include <glm/ext/quaternion_common.hpp>
#include <glm/ext/quaternion_geometric.hpp>
#include <glm/ext/vector_float3.hpp>
#include <limits>
#include <optional>

Ray::Ray(glm::vec3 origin, glm::vec3 direction)
{
    this->origin = origin;
    this->direction = direction;
}

std::optional<glm::vec3> Ray::IntersectsTriangle(std::array<glm::vec3, 3> triangle)
{
    // Moeller-Trumbore btw

    constexpr float epsilon = std::numeric_limits<float>::epsilon();

    glm::vec3 a = triangle[0];
    glm::vec3 b = triangle[1];
    glm::vec3 c = triangle[2];

    glm::vec3 ab = b - a;
    glm::vec3 ac = c - a;

    const glm::vec3 normal = glm::cross(ab, ac);
    
    // Backface culling disabled (assumes CCW).
    if (false) if (glm::dot(normal, direction) > 0) return std::nullopt;

    glm::vec3 ray_cross_ac = glm::cross(direction, ac);
    float det = dot(ab, ray_cross_ac);

    if (glm::abs(det) < epsilon) return std::nullopt; // ray is parralel to triangle.

    float inv_det = 1.0f / det;
    glm::vec3 s = origin - a;
    float u = inv_det * glm::dot(s, ray_cross_ac);

    if ((u < -epsilon) || (u - 1 > epsilon)) return std::nullopt; // ray passes outside AC bounds.

    glm::vec3 s_cross_ab = glm::cross(s, ab);
    float v = inv_det * glm::dot(direction, s_cross_ab);

    if ((v < -epsilon) || (u + v - 1 > epsilon)) return std::nullopt; // ray passes outside AB bounds.

    // Ray confirmed to intersect.
    float t = inv_det  * glm::dot(ac, s_cross_ab);

    if (t > epsilon) // Ray intersection.
    {
        return glm::vec3(origin + direction * t);
    }
    else // Line intersection, but not a ray intersection.
    {
        return std::nullopt;
    }
}

std::optional<glm::vec3> Ray::IntersectsPlane(glm::vec3 point, glm::vec3 normal)
{
    constexpr float epsilon = std::numeric_limits<float>::epsilon();

    glm::vec3 x = glm::vec3(1.0f, 0.0f, 0.0f);
    glm::vec3 n = normal;

    glm::vec3 pc = glm::normalize(glm::cross(x, n));
    glm::vec3 pb = glm::normalize(glm::cross(n, pc));
    
    glm::vec3 a = point;
    glm::vec3 b = a + pb;
    glm::vec3 c = a + pc;

    glm::vec3 ab = b - a;
    glm::vec3 ac = c - a;

    glm::vec3 ray_cross_ac = glm::cross(direction, ac);
    float det = dot(ab, ray_cross_ac);

    if (glm::abs(det) < epsilon) return std::nullopt; // ray is parralel to triangle.

    float inv_det = 1.0f / det;
    glm::vec3 s = origin - a;

    glm::vec3 s_cross_ab = glm::cross(s, ab);

    // Ray confirmed to intersect.
    float t = inv_det  * glm::dot(ac, s_cross_ab);

    if (t > epsilon) // Ray intersection.
    {
        return glm::vec3(origin + direction * t);
    }
    else // Line intersection, but not a ray intersection.
    {
        return std::nullopt;
    }
}

Ray Ray::MouseRay(glm::vec2 ndc, Camera &camera)
{
    Ray ray = Ray();

    glm::vec4 near = glm::vec4(ndc, -1.0f, 1.0f);
    glm::vec4 far = glm::vec4(ndc, 1.0f, 1.0f);

    glm::mat4 inv_proj = glm::inverse(camera.GetProjectionMatrix());
    glm::mat4 inv_view = glm::inverse(camera.GetViewMatrix());

    near = inv_view * inv_proj * near;
    far = inv_view * inv_proj * far;
    
    near /= near.w;
    far /= far.w;

    ray.origin = camera.GetPosition();
    ray.direction = glm::normalize(far - near);
    
    return ray;
}
