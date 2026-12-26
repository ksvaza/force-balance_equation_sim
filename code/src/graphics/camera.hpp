#pragma once

#include "platform/window.hpp"
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/trigonometric.hpp>

class Camera
{
private:
    glm::mat4 viewMatrix = glm::mat4(1);
    glm::mat4 projectionMatrix = glm::mat4(1);

    glm::vec3 pos = glm::vec3(0.0f, 0.0f, 5.0f);
    glm::vec3 target = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);

    float fovy = glm::radians(45.0f);

    Window* window = 0;

    void UpdateProjectionMatrix();
    void UpdateViewMatrix();

public:
    Camera() = default;
    ~Camera() = default;

    explicit Camera(Window& window, float fovy = glm::radians(45.0f), glm::vec3 pos  = glm::vec3(0.0f, 0.0f, 5.0f));

    void UpdateMatricies();
    void UpdateFovy(float fovy);
    void UpdatePosition(glm::vec3 pos);

    const glm::mat4& GetViewMatrix() const;
    const glm::mat4& GetProjectionMatrix() const;
};
