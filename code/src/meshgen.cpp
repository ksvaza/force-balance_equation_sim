#include "mesh.hpp"


Mesh Mesh::Quad(float size)
{
    Mesh m = Mesh();

    std::vector<Vertex> v;
    v.reserve(4);

    v.push_back
    (
        Vertex
        (
            glm::vec3(size / 2.0f, size / 2.0f, 0.0f),
            glm::vec2(0.0f, 1.0f)
        )
    );
    v.push_back
    (
        Vertex
        (
            glm::vec3(size / 2.0f, size / -2.0f, 0.0f),
            glm::vec2(0.0f, 0.0f)
        )
    );
    v.push_back
    (
        Vertex
        (
            glm::vec3(size / -2.0f, size / -2.0f, 0.0f),
            glm::vec2(1.0f, 0.0f)
        )
    );
    v.push_back
    (
        Vertex
        (
            glm::vec3(size / -2.0f, size / 2.0f, 0.0f),
            glm::vec2(1.0f, 1.0f)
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
Mesh Mesh::Quad(float size, glm::vec3 pos)
{
    Mesh m = Quad(size);

    for (Vertex &v : m.vertices)
    {
        v.position += pos;
    }

    return m;
}
Mesh Mesh::Quad(float size, glm::vec3 pos, glm::vec3 normal) // not implemented
{
    (void)size; (void)pos; (void)normal;

    Mesh m = Mesh();

    // nava vel, bija slinkums

    return m;
}

// deprecated
// --------------------------------------------------------------------------------------------------------------------------------

void Mesh::AddQuad(Vertex* vertices, unsigned int* indices, int quad, glm::vec3 normal, float size, float textureRepeat)
{
    glm::vec3 up = (normal.y != 0.0f) ? glm::vec3(0.0f, 0.0f, -normal.y) : glm::vec3(0.0f, 1.0f, 0.0f);
    glm::vec3 right = glm::cross(up, normal);
    glm::vec3 centre = normal * (size * 0.5f);
    const glm::vec2 corners[4] = { {0.0f, 0.0f}, {1.0f, 0.0f}, {1.0f, 1.0f}, {0.0f, 1.0f} };

    for (int i = 0; i < 4; i++)
    {
        glm::vec2 corner = corners[i];
        Vertex* vertex = &vertices[quad * 4 + i];
        vertex->position = centre + right * ((corner.x - 0.5f) * size) + up * ((corner.y - 0.5f) * size);
        vertex->normal = normal;
        vertex->texCoord = corner * textureRepeat;
    }

    const unsigned int order[6] = { 0, 1, 2, 0, 2, 3 };
    for (int i = 0; i < 6; i++)
    {
        indices[quad * 6 + i] = quad * 4 + order[i];
    }
}

void Mesh::GenerateCube(Mesh* mesh, float size)
{
    const glm::vec3 normals[6] = {
        { 1.0f,  0.0f,  0.0f}, {-1.0f,  0.0f,  0.0f},
        { 0.0f,  1.0f,  0.0f}, { 0.0f, -1.0f,  0.0f},
        { 0.0f,  0.0f,  1.0f}, { 0.0f,  0.0f, -1.0f},
    };
    Vertex vertices[24];
    unsigned int indices[36];

    for (int face = 0; face < 6; face++)
    {
        AddQuad(vertices, indices, face, normals[face], size, 1.0f);
    }
    mesh->Create(vertices, 24, indices, 36);
}

void Mesh::GeneratePlane(Mesh* mesh, float size, float textureRepeat)
{
    Vertex vertices[4];
    unsigned int indices[6];

    AddQuad(vertices, indices, 0, glm::vec3(0.0f, 1.0f, 0.0f), size, textureRepeat);
    for (int i = 0; i < 4; i++)
    {
        vertices[i].position.y = 0.0f;
    }
    mesh->Create(vertices, 4, indices, 6);
}

void Mesh::GenerateQuad(Mesh* mesh, float size, float textureRepeat, glm::vec3 normal)
{
    Vertex vertices[4];
    unsigned int indices[6];

    AddQuad(vertices, indices, 0, normal, size, textureRepeat);
    for (int i = 0; i < 4; i++)
    {
        vertices[i].position.y = 0.0f;
    }
    mesh->Create(vertices, 4, indices, 6);
}

// --------------------------------------------------------------------------------------------------------------------------------
