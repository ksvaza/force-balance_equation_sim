#include "mesh/mesh.hpp"

#include <glad/glad.h>
#include <algorithm>

Mesh::Mesh(std::size_t vertexCount)
{
    vertices.reserve(vertexCount);
}

void Mesh::Delete()
{
    if (ebo) glDeleteBuffers(1, &ebo);
    if (vbo) glDeleteBuffers(1, &vbo);
    if (vao) glDeleteVertexArrays(1, &vao);
    vao = 0;
    vbo = 0;
    ebo = 0;
    indexCount = 0;

    vertices.clear();
}

void Mesh::SetCustomShader(std::optional<Shader> shader)
{
    customShader = shader;
}

std::size_t Mesh::GetVertexCount() const
{
    return vertices.size();
}
const std::vector<Vertex>& Mesh::GetVertices() const
{
    return vertices;
}

std::vector<Vertex> Mesh::GetVertices(std::size_t offset, std::size_t count) const
{
    if (offset >= vertices.size()) return {};
    
    std::size_t av = vertices.size() - offset;
    if (count > av) count = av;

    return std::vector<Vertex>(vertices.begin() + offset, vertices.begin() + offset + count);
}

void Mesh::UpdateVertices(std::size_t offset, const std::vector<Vertex>& update)
{
    if (offset >= vertices.size()) return;

    std::size_t count = std::min(update.size(), vertices.size() - offset);

    std::copy_n(update.begin(), count, vertices.begin() + offset);

    verticesChanged = true;
}

void Mesh::AppendVertex(Vertex& vertex)
{
    vertices.push_back(vertex);
    vertexSizeChanged = true;
}

bool Mesh::AppendVertices(const std::vector<Vertex> &vertices)
{
    if (vertices.empty()) return false;

    this->vertices.insert(this->vertices.end(), vertices.begin(), vertices.end());
    vertexSizeChanged = true;

    return true;
}

