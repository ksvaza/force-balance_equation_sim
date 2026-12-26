#include "graphics/camera.hpp"
#include "camera.hpp"
#include "platform/window.hpp"
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/quaternion_geometric.hpp>
#include <glm/trigonometric.hpp>

Camera::Camera(Window& window, float fovy, float radius, glm::vec3 pos)
{
    this->window = &window;
    this->target = pos;
    d = radius;
    UpdateOrbit();
    this->fovy = fovy;
    UpdateProjectionMatrix();
    UpdateViewMatrix();
}

void Camera::UpdateProjectionMatrix()
{
    if (!window) return;

    projectionMatrix = glm::perspective(fovy, window->AspectRatio(), 0.1f, 100.0f);
}

void Camera::UpdateViewMatrix()
{
    viewMatrix = glm::lookAt(pos, target, up);
}

void Camera::UpdateOrbit()
{
    pos = target + d * glm::vec3(cos(pitch) * sin(yaw), sin(pitch), cos(pitch) * cos(yaw));
}

void Camera::Orbit(glm::vec2 delta)
{
    const float theta_speed = 0.0025f;
    const float phi_speed = 0.0025f;

    yaw += theta_speed * -delta.x;
    pitch += phi_speed * -delta.y;

    if (pitch > glm::radians(89.0f)) pitch = glm::radians(89.0f);
    if (pitch < glm::radians(-89.0f)) pitch = glm::radians(-89.0f);

    UpdateOrbit();
}

void Camera::Zoom(glm::vec2 scroll)
{
    const float d_speed = 0.1f;

    d *= (1.0f - scroll.y * d_speed);
    if (d < 0.1f) d = 0.1f;

    UpdateOrbit();
}

void Camera::UpdateMatricies()
{
    if (!window) return;

    if (window->AspectChanged()) UpdateProjectionMatrix();
    UpdateViewMatrix();
}

void Camera::UpdateFovy(float fovy)
{
    this->fovy = fovy;
    UpdateProjectionMatrix();
}

void Camera::UpdatePosition(glm::vec3 pos)
{
    this->target = pos;
    UpdateViewMatrix();
}

glm::vec3 Camera::GetPosition() const
{
    return pos;
}

glm::vec3 Camera::GetLookDirection() const
{
    return (pos != target) ? glm::normalize(target - pos) : glm::vec3();
}

const glm::mat4& Camera::GetViewMatrix() const
{
    return viewMatrix;
}

const glm::mat4& Camera::GetProjectionMatrix() const
{
    return projectionMatrix;
}
