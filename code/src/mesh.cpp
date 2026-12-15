#include "mesh.hpp"
#include <algorithm>
#include <cstdio>
#include <stddef.h>
#include <glad/glad.h>

void Mesh::Create(const Vertex* vertices, int vertexCount, const unsigned int* indices, int indexCount)
{
    this->indexCount = indexCount;

    // glGenVertexArrays(1, &vao);
    // glGenBuffers(1, &vbo);
    // glGenBuffers(1, &ebo);

    glBindVertexArray(vao);

    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, vertexCount * sizeof(Vertex), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indexCount * sizeof(unsigned int), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texCoord));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);
}

Mesh::Mesh(std::size_t vertexCount, std::size_t faceCount)
{
    vertices.reserve(vertexCount);
    faces.reserve(faceCount);
}

void Mesh::Delete()
{
    glDeleteBuffers(1, &ebo);
    glDeleteBuffers(1, &vbo);
    glDeleteVertexArrays(1, &vao);
    vao = 0;
    vbo = 0;
    ebo = 0;
    indexCount = 0;

    vertices.clear();
    faces.clear();
}

void Mesh::SetCustomShader(std::optional<Shader> shader)
{
    customShader = shader;
}

void Mesh::Rebuild()
{
    if (vertices.empty() || faces.empty()) return;

    if (!vao) glGenVertexArrays(1, &vao);
    if (!vbo) glGenBuffers(1, &vbo);
    if (!ebo) glGenBuffers(1, &ebo);

    this->indexCount = faces.size() * 3;

    glBindVertexArray(vao);

    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indexCount * sizeof(unsigned int), faces.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texCoord));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);

    vertexSizeChanged = false;
    verticesChanged = false;
    faceSizeChanged = false;
}

void Mesh::Update()
{
    if (vertexSizeChanged || faceSizeChanged)
    {
        Rebuild();
    }
    else
    {
        glBindVertexArray(vao);

        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferSubData(GL_ARRAY_BUFFER, 0, vertices.size() * sizeof(Vertex), vertices.data());

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
        glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, 0, faces.size() * sizeof(Face), faces.data());

        glBindVertexArray(0);

        verticesChanged = false;
    }
}

void Mesh::Draw()
{
    if (vertexSizeChanged || faceSizeChanged) Rebuild();
    if (verticesChanged) Update();

    if (customShader) customShader->Use();
    glBindVertexArray(vao);
    glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, (void*)0);
}

void Mesh::Print()
{
    printf("\nMesh (vertexCount=%lld, faceCount=%lld)\n", vertices.size(), faces.size());
    printf("\tCustom shader = %s\n", customShader ? "true" : "false");
    printf("\tvertexSizeChanged = %s\n", vertexSizeChanged ? "true" : "false");
    printf("\verticesChanged = %s\n", verticesChanged ? "true" : "false");
    printf("\tfaceSizeChanged = %s\n", faceSizeChanged ? "true" : "false");
    printf("\tindexCount = %lld\n", indexCount);
    std::size_t i = 0;
    for (const Vertex &v : vertices)
    {
        printf
        (
            "\tVertex %lld\n\t\tpos=(%f, %f, %f)\n\t\tnormal=(%f, %f, %f)\n\t\ttexCoord=(%f, %f)\n",
            i,
            v.position.x, v.position.y, v.position.z,
            v.normal.x, v.normal.y, v.normal.z,
            v.texCoord.x, v.texCoord.y
        );
        i++;
    }
    i = 0;
    for (const Face &f : faces)
    {
        printf
        (
            "\tFace %lld = (%u, %u, %u)\n",
            i, f.at(0), f.at(1), f.at(2)
        );
        i++;
    }
}

std::size_t Mesh::GetVertexCount()
{
    return vertices.size();
}
const std::vector<Vertex>& Mesh::GetVertices()
{
    return vertices;
}
std::vector<Vertex> Mesh::GetVertices(std::size_t offset, std::size_t count)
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
void Mesh::AppendFace(Face& face)
{
    faces.push_back(face);
    faceSizeChanged = true;
}
bool Mesh::AppendVertices(std::vector<Vertex> vertices)
{
    if (vertices.empty()) return false;

    this->vertices.insert(this->vertices.end(), vertices.begin(), vertices.end());
    vertexSizeChanged = true;

    return true;
}
bool Mesh::AppendFaces(std::vector<Face> faces)
{
    if (faces.empty()) return false;

    this->faces.insert(this->faces.end(), faces.begin(), faces.end());
    faceSizeChanged = true;

    return true;
}
bool Mesh::AppendMesh(Mesh& mesh)
{
    unsigned int offset = vertices.size();
    if (!AppendVertices(mesh.vertices)) return false;

    std::vector<Face> fs = mesh.faces;
    for (Face &f : fs) for (unsigned int &i : f)
    {
        i += offset;
    }

    if (!AppendFaces(fs)) return false;
    return true;
}


