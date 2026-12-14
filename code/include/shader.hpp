#pragma once
#include <glm/glm.hpp>

struct Shader
{
    unsigned int program = 0;

    int Create(const char* vertexPath, const char* fragmentPath);
    void Delete();
    void Use();

    void SetInt(const char* name, int value);
    void SetFloat(const char* name, float value);
    void SetVec3(const char* name, glm::vec3 value);
    void SetMat3(const char* name, glm::mat3 value);
    void SetMat4(const char* name, glm::mat4 value);
};
