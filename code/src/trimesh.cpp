#include "trimesh.hpp"
#include <cstdio>
#include <stddef.h>
#include <glad/glad.h>
#include <vector>


Trimesh::Trimesh(std::size_t vertexCount, std::size_t faceCount) : Mesh(vertexCount)
{
    faces.reserve(faceCount);
}

void Trimesh::Delete()
{
    Mesh::Delete();
    faces.clear();
    faceSizeChanged = true;
}

void Trimesh::Rebuild()
{
    if (vertices.empty() || faces.empty()) return;

    if (!vao) glGenVertexArrays(1, &vao);
    if (!vbo) glGenBuffers(1, &vbo);
    if (!ebo) glGenBuffers(1, &ebo);

    this->indexCount = faces.size() * 3;

    glBindVertexArray(vao);

    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_DYNAMIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indexCount * sizeof(unsigned int), faces.data(), GL_DYNAMIC_DRAW);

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

void Trimesh::Update()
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

void Trimesh::Draw()
{
    if (vertexSizeChanged || faceSizeChanged) Rebuild();
    if (verticesChanged) Update();

    if (customShader) customShader->Use();

    if (!vao) return;
    glBindVertexArray(vao);
    glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, (void*)0);
}

void Trimesh::Print()
{
    printf("\nMesh (vertexCount=%lld, faceCount=%lld)\n", vertices.size(), faces.size());
    printf("\tCustom shader = %s\n", customShader ? "true" : "false");
    printf("\tvertexSizeChanged = %s\n", vertexSizeChanged ? "true" : "false");
    printf("\tverticesChanged = %s\n", verticesChanged ? "true" : "false");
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

void Trimesh::AppendFace(Face& face)
{
    faces.push_back(face);
    faceSizeChanged = true;
}

bool Trimesh::AppendFaces(std::vector<Face> faces)
{
    if (faces.empty()) return false;

    this->faces.insert(this->faces.end(), faces.begin(), faces.end());
    faceSizeChanged = true;

    return true;
}

bool Trimesh::AppendMesh(Trimesh& mesh)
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

// Mesh generation functions
// --------------------------------------------------------------------------------------------------------------------------------


Trimesh Trimesh::Quad(float size)
{
    Trimesh m = Trimesh();

    std::vector<Vertex> v;
    v.reserve(4);

    v.push_back
    (
        Vertex
        (
            glm::vec3(size / 2.0f, size / 2.0f, 0.0f),
            glm::vec2(1.0f, 1.0f)
        )
    );
    v.push_back
    (
        Vertex
        (
            glm::vec3(size / 2.0f, size / -2.0f, 0.0f),
            glm::vec2(1.0f, 0.0f)
        )
    );
    v.push_back
    (
        Vertex
        (
            glm::vec3(size / -2.0f, size / -2.0f, 0.0f),
            glm::vec2(0.0f, 0.0f)
        )
    );
    v.push_back
    (
        Vertex
        (
            glm::vec3(size / -2.0f, size / 2.0f, 0.0f),
            glm::vec2(0.0f, 1.0f)
        )
    );

    std::vector<Face> f;
    f.reserve(2);
    
    f.push_back(Face({0, 3, 1}));
    f.push_back(Face({1, 3, 2}));

    m.AppendVertices(v);
    m.AppendFaces(f);

    return m;
}

Trimesh Trimesh::Quad(float size, glm::vec3 pos)
{
    Trimesh m = Quad(size);

    for (Vertex &v : m.vertices)
    {
        v.position += pos;
    }

    return m;
}

Trimesh Trimesh::Quad(float size, glm::vec3 pos, glm::vec3 normal) // not implemented
{
    (void)size; (void)pos; (void)normal;

    Trimesh m = Trimesh();

    // nava vel, bija slinkums

    return m;
}

Trimesh Trimesh::Rectangle(glm::vec2 size)
{
    Trimesh m = Trimesh();

    std::vector<Vertex> v;
    v.reserve(4);

    v.push_back
    (
        Vertex
        (
            glm::vec3(size.x / 2.0f, size.y / 2.0f, 0.0f),
            glm::vec2(1.0f, 1.0f)
        )
    );
    v.push_back
    (
        Vertex
        (
            glm::vec3(size.x / 2.0f, size.y / -2.0f, 0.0f),
            glm::vec2(1.0f, 0.0f)
        )
    );
    v.push_back
    (
        Vertex
        (
            glm::vec3(size.x / -2.0f, size.y / -2.0f, 0.0f),
            glm::vec2(0.0f, 0.0f)
        )
    );
    v.push_back
    (
        Vertex
        (
            glm::vec3(size.x / -2.0f, size.y / 2.0f, 0.0f),
            glm::vec2(0.0f, 1.0f)
        )
    );

    std::vector<Face> f;
    f.reserve(2);
    
    f.push_back(Face({0, 3, 1}));
    f.push_back(Face({1, 3, 2}));

    m.AppendVertices(v);
    m.AppendFaces(f);

    return m;
}

Trimesh Trimesh::Rectangle(glm::vec2 size, glm::vec3 pos)
{
    Trimesh m = Rectangle(size);

    for (Vertex &v : m.vertices)
    {
        v.position += pos;
    }

    return m;
}
