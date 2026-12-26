#include "graphics/camera.hpp"
#include "platform/window.hpp"
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>

Camera::Camera(Window& window, float fovy, glm::vec3 pos)
{
    this->window = &window;
    this->pos = pos;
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
    this->pos = pos;
    UpdateViewMatrix();
}

const glm::mat4& Camera::GetViewMatrix() const
{
    return viewMatrix;
}

const glm::mat4& Camera::GetProjectionMatrix() const
{
    return projectionMatrix;
}
