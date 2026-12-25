#include "mesh/trimesh.hpp"
#include "mesh/mesh.hpp"
#include <cstdio>
#include <stddef.h>
#include <glad/glad.h>
#include <vector>


Trimesh::Trimesh(std::size_t vertexCount, std::size_t triangleCount) : Mesh(vertexCount)
{
    triangles.reserve(triangleCount);
}

void Trimesh::Delete()
{
    Mesh::Delete();
    triangles.clear();
    triangleSizeChanged = true;
}

void Trimesh::Rebuild()
{
    if (vertices.empty() || triangles.empty()) return;

    if (!vao) glGenVertexArrays(1, &vao);
    if (!vbo) glGenBuffers(1, &vbo);
    if (!ebo) glGenBuffers(1, &ebo);

    this->indexCount = triangles.size() * 3;

    glBindVertexArray(vao);

    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_DYNAMIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indexCount * sizeof(unsigned int), triangles.data(), GL_DYNAMIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texCoord));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);

    vertexSizeChanged = false;
    verticesChanged = false;
    triangleSizeChanged = false;
}

void Trimesh::Update()
{
    if (vertexSizeChanged || triangleSizeChanged)
    {
        Rebuild();
    }
    else
    {
        glBindVertexArray(vao);

        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferSubData(GL_ARRAY_BUFFER, 0, vertices.size() * sizeof(Vertex), vertices.data());

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
        glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, 0, triangles.size() * sizeof(Triangle), triangles.data());

        glBindVertexArray(0);

        verticesChanged = false;
    }
}

void Trimesh::Draw()
{
    if (vertexSizeChanged || triangleSizeChanged) Rebuild();
    if (verticesChanged) Update();

    if (customShader) customShader->Use();

    if (!vao) return;
    glBindVertexArray(vao);
    glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, (void*)0);
}

void Trimesh::Print()
{
    printf("\nMesh (vertexCount=%lld, triangleCount=%lld)\n", vertices.size(), triangles.size());
    printf("\tCustom shader = %s\n", customShader ? "true" : "false");
    printf("\tvertexSizeChanged = %s\n", vertexSizeChanged ? "true" : "false");
    printf("\tverticesChanged = %s\n", verticesChanged ? "true" : "false");
    printf("\ttriangleSizeChanged = %s\n", triangleSizeChanged ? "true" : "false");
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
    for (const Triangle &t : triangles)
    {
        printf
        (
            "\tTriangle %lld = (%u, %u, %u)\n",
            i, t.at(0), t.at(1), t.at(2)
        );
        i++;
    }
}

std::size_t Trimesh::GetTriangleCount() const
{
    return triangles.size();
}
const std::vector<Triangle>& Trimesh::GetTriangles() const
{
    return triangles;
}

void Trimesh::AppendTriangle(Triangle& triangle)
{
    triangles.push_back(triangle);
    triangleSizeChanged = true;
}

bool Trimesh::AppendTriangles(std::vector<Triangle> triangles)
{
    if (triangles.empty()) return false;

    this->triangles.insert(this->triangles.end(), triangles.begin(), triangles.end());
    triangleSizeChanged = true;

    return true;
}

bool Trimesh::AppendMesh(Trimesh& mesh)
{
    unsigned int offset = vertices.size();
    if (!AppendVertices(mesh.vertices)) return false;

    std::vector<Triangle> ts = mesh.triangles;
    for (Triangle &t : ts) for (unsigned int &i : t)
    {
        i += offset;
    }

    if (!AppendTriangles(ts)) return false;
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

    std::vector<Triangle> t;
    t.reserve(2);
    
    t.push_back(Triangle({0, 3, 1}));
    t.push_back(Triangle({1, 3, 2}));

    m.AppendVertices(v);
    m.AppendTriangles(t);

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

    std::vector<Triangle> t;
    t.reserve(2);
    
    t.push_back(Triangle({0, 3, 1}));
    t.push_back(Triangle({1, 3, 2}));

    m.AppendVertices(v);
    m.AppendTriangles(t);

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

Trimesh Trimesh::Hexagon(float edge, glm::vec3 pos)
{
    Trimesh m = Trimesh();

    std::vector<Vertex> v;
    v.reserve(7);

    float step = edge * sqrt(3) / 2.0f;

    v.push_back
    (
        Vertex
        (
            pos,
            glm::vec2(0.5f, 0.5f)
        )
    );
    v.push_back
    (
        Vertex
        (
            pos + glm::vec3(edge, 0.0f, 0.0f),
            glm::vec2(1.0f, 0.5f)
        )
    );
    v.push_back
    (
        Vertex
        (
            pos + glm::vec3(edge / 2.0f, -step, 0.0f),
            glm::vec2((1 + 0.5f) / 2.0f, 0.0f)
        )
    );
    v.push_back
    (
        Vertex
        (
            pos + glm::vec3(-edge / 2.0f, -step, 0.0f),
            glm::vec2((1 - 0.5f) / 2.0f, 0.0f)
        )
    );
    v.push_back
    (
        Vertex
        (
            pos + glm::vec3(-edge, 0.0f, 0.0f),
            glm::vec2(0.0f, 0.5f)
        )
    );
    v.push_back
    (
        Vertex
        (
            pos + glm::vec3(-edge / 2.0f, step, 0.0f),
            glm::vec2((1 - 0.5f) / 2.0f, 1.0f)
        )
    );
    v.push_back
    (
        Vertex
        (
            pos + glm::vec3(edge / 2.0f, step, 0.0f),
            glm::vec2((1 + 0.5f) / 2.0f, 1.0f)
        )
    );

    std::vector<Triangle> t;
    t.reserve(6);
    
    t.push_back(Triangle({0, 2, 1}));
    t.push_back(Triangle({0, 3, 2}));
    t.push_back(Triangle({0, 4, 3}));
    t.push_back(Triangle({0, 5, 4}));
    t.push_back(Triangle({0, 6, 5}));
    t.push_back(Triangle({0, 1, 6}));

    m.AppendVertices(v);
    m.AppendTriangles(t);

    return m;
}

Trimesh Trimesh::Cloth(glm::vec2 size, unsigned int w, unsigned int h, glm::vec3 pos)
{
    Trimesh m = Trimesh();
    if (!w || !h) return m;

    std::vector<Vertex> vs;
    vs.reserve(w * h);

    float x_step = (w > 1) ? (size.x / (float)(w - 1)) : 0.0f;
    float y_step = (h > 1) ? (size.y / (float)(h - 1)) : 0.0f;

    for (unsigned int y = 0; y < h; y++) for (unsigned int x = 0; x < w; x++)
    {
        Vertex v = Vertex
        (
            pos + glm::vec3((float)x * x_step, (float)y * y_step, 0.0f) + glm::vec3(-size / 2.0f, 0.0f),
            glm::vec2((w > 1) ? ((float)x / (float)(w - 1)) : 0.0f, (h > 1) ? ((float)y / (float)(h - 1)) : 0.0f)
        );
        vs.push_back(v);
    }

    std::vector<Triangle> ts;
    if ((w != 1) && (h != 1)) ts.reserve((w - 1) * (h - 1) * 2);
    else if (h == 1) ts.reserve(w - 1);
    else if (w == 1) ts.reserve(h - 1);

    if ((w != 1) && (h != 1)) for (unsigned int y = 0; y < (h - 1); y++) for (unsigned int x = 0; x < (w - 1); x++)
    {
        Triangle t1 = ((!(x%2)) == (!(y%2))) ?
            Triangle{
                y * w + x,
                (y + 1) * w + (x + 1),
                y * w + (x + 1)
            }:
            Triangle{
                y * w + (x + 1),
                y * w + x,
                (y + 1) * w + x
            }
        ;

        Triangle t2 = (!(x%2) == !(y%2)) ?
            Triangle{
                y * w + x,
                (y + 1) * w + x,
                (y + 1) * w + (x + 1)
            }:
            Triangle{
                y * w + (x + 1),
                (y + 1) * w + x,
                (y + 1) * w + (x + 1)
            }
        ;
        ts.push_back(t1);
        ts.push_back(t2);
    }
    else if (h == 1) for (unsigned int x = 0; x < (w - 1); x++)
    {
        Triangle t = {x, x + 1, x};
        ts.push_back(t);
    }
    else if (w == 1) for (unsigned int y = 0; y < (h - 1); y++)
    {
        Triangle t = {y, y + 1, y};
        ts.push_back(t);
    }

    m.AppendVertices(vs);
    if ((w != 1) || (h != 1)) m.AppendTriangles(ts);

    return m;
}
