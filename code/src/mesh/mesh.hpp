#pragma once

#include "graphics/shader.hpp"
#include <cstddef>
#include <glm/glm.hpp>
#include <optional>
#include <vector>

class Vertex
{
public:
    Vertex() = default;
    explicit Vertex(glm::vec3 position);
    Vertex(glm::vec3 position, glm::vec3 normal);
    Vertex(glm::vec3 position, glm::vec2 texCoord);
    Vertex(glm::vec3 position, glm::vec3 normal, glm::vec2 texCoord);
    ~Vertex() {};

    glm::vec3 position = glm::vec3();
    glm::vec3 normal = glm::vec3();
    glm::vec2 texCoord = glm::vec3();
};

class Mesh
{
protected:
    std::vector<Vertex> vertices;
    bool vertexSizeChanged = true;
    bool verticesChanged = false;

    unsigned int vao = 0;
    unsigned int vbo = 0;
    unsigned int ebo = 0;
    std::size_t indexCount = 0;

    std::optional<Shader> customShader = std::nullopt;

    Mesh() = default;
    explicit Mesh(std::size_t vertexCount);

public:
    virtual ~Mesh() = default;

    virtual void Delete();
    virtual void Rebuild() = 0;
    virtual void Update() = 0;
    virtual void Draw() = 0;
    virtual void Print() = 0;

    void SetCustomShader(std::optional<Shader> shader);

    std::size_t GetVertexCount() const;
    const std::vector<Vertex>& GetVertices() const;
    std::vector<Vertex> GetVertices(std::size_t offset, std::size_t count) const;

    void UpdateVertices(std::size_t offset, const std::vector<Vertex>& update);

    void AppendVertex(Vertex &vertex);
    bool AppendVertices(const std::vector<Vertex> &vertices);
};
