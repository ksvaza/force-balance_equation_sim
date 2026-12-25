#include "mesh/mesh.hpp"

Vertex::Vertex(glm::vec3 position)
{
    this->position = position;
    this->normal = glm::vec3(0.0f, 0.0f, -1.0f);
    this->texCoord = glm::vec2();
}

Vertex::Vertex(glm::vec3 position, glm::vec3 normal)
{
    this->position = position;
    this->normal = normal;
    this->texCoord = glm::vec2();
}

Vertex::Vertex(glm::vec3 position, glm::vec2 texCoord)
{
    this->position = position;
    this->normal = glm::vec3(0.0f, 0.0f, -1.0f);
    this->texCoord = texCoord;
}

Vertex::Vertex(glm::vec3 position, glm::vec3 normal, glm::vec2 texCoord)
{
    this->position = position;
    this->normal = normal;
    this->texCoord = texCoord;
}
