#include "mesh/linemesh.hpp"

#include <cstdio>
#include <stddef.h>
#include <glad/glad.h>
#include <vector>

Linemesh::Linemesh(std::size_t vertexCount, std::size_t lineCount) : Mesh(vertexCount)
{
    lines.reserve(lineCount);
}

void Linemesh::Delete()
{
    Mesh::Delete();
    lines.clear();
    lineSizeChanged = true;
}

void Linemesh::Rebuild()
{
    if (vertices.empty() || lines.empty()) return;

    if (!vao) glGenVertexArrays(1, &vao);
    if (!vbo) glGenBuffers(1, &vbo);
    if (!ebo) glGenBuffers(1, &ebo);

    this->indexCount = lines.size() * 2;

    glBindVertexArray(vao);

    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_DYNAMIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indexCount * sizeof(unsigned int), lines.data(), GL_DYNAMIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texCoord));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);

    vertexSizeChanged = false;
    verticesChanged = false;
    lineSizeChanged = false;
}

void Linemesh::Update()
{
    if (vertexSizeChanged || lineSizeChanged)
    {
        Rebuild();
    }
    else
    {
        glBindVertexArray(vao);

        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferSubData(GL_ARRAY_BUFFER, 0, vertices.size() * sizeof(Vertex), vertices.data());

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
        glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, 0, lines.size() * sizeof(Line), lines.data());

        glBindVertexArray(0);

        verticesChanged = false;
    }
}

void Linemesh::Draw()
{
    if (vertexSizeChanged || lineSizeChanged) Rebuild();
    if (verticesChanged) Update();

    if (customShader) customShader->Use();
    
    if (!vao) return;
    glBindVertexArray(vao);
    glDrawElements(GL_LINES, indexCount, GL_UNSIGNED_INT, (void*)0);
}

void Linemesh::Print()
{
    printf("\nMesh (vertexCount=%lld, lineCount=%lld)\n", vertices.size(), lines.size());
    printf("\tCustom shader = %s\n", customShader ? "true" : "false");
    printf("\tvertexSizeChanged = %s\n", vertexSizeChanged ? "true" : "false");
    printf("\tverticesChanged = %s\n", verticesChanged ? "true" : "false");
    printf("\tlineSizeChanged = %s\n", lineSizeChanged ? "true" : "false");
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
    for (const Line &l : lines)
    {
        printf
        (
            "\tLine %lld = (%u, %u)\n",
            i, l.at(0), l.at(1)
        );
        i++;
    }
}

std::size_t Linemesh::GetLineCount() const
{
    return lines.size();
}

const std::vector<Line>& Linemesh::GetLines() const
{
    return lines;
}

bool Linemesh::LineExists(const Line &line) const
{
    for (const Line &l : lines) if
        (((l[0] == line[0]) && (l[1] == line[1])) ||
        ((l[0] == line[1]) && (l[1] == line[0])))
    return true;
    return false;
}

void Linemesh::AppendLine(const Line& line)
{
    lines.push_back(line);
    lineSizeChanged = true;
}

bool Linemesh::AppendLines(const std::vector<Line> lines)
{
    if (lines.empty()) return false;

    this->lines.insert(this->lines.end(), lines.begin(), lines.end());
    lineSizeChanged = true;

    return true;
}

bool Linemesh::AppendMesh(Linemesh& mesh)
{
    unsigned int offset = vertices.size();
    if (!AppendVertices(mesh.vertices)) return false;

    std::vector<Line> ls = mesh.lines;
    for (Line &l : ls) for (unsigned int &i : l)
    {
        i += offset;
    }

    if (!AppendLines(ls)) return false;
    return true;
}

// Mesh generation functions
// --------------------------------------------------------------------------------------------------------------------------------


Linemesh Linemesh::Quad(float size)
{
    Linemesh m = Linemesh();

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

    std::vector<Line> l;
    l.reserve(5);
    
    l.push_back(Line({0, 1}));
    l.push_back(Line({1, 2}));
    l.push_back(Line({2, 3}));
    l.push_back(Line({3, 0}));
    l.push_back(Line({3, 1}));

    m.AppendVertices(v);
    m.AppendLines(l);

    return m;
}

Linemesh Linemesh::Quad(float size, glm::vec3 pos)
{
    Linemesh m = Quad(size);

    for (Vertex &v : m.vertices)
    {
        v.position += pos;
    }

    return m;
}

Linemesh Linemesh::Quad(float size, glm::vec3 pos, glm::vec3 normal) // not implemented
{
    (void)size; (void)pos; (void)normal;

    Linemesh m = Linemesh();

    // nava vel, bija slinkums

    return m;
}

Linemesh Linemesh::Rectangle(glm::vec2 size)
{
    Linemesh m = Linemesh();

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

    std::vector<Line> l;
    l.reserve(5);
    
    l.push_back(Line({0, 1}));
    l.push_back(Line({1, 2}));
    l.push_back(Line({2, 3}));
    l.push_back(Line({3, 0}));
    l.push_back(Line({3, 1}));

    m.AppendVertices(v);
    m.AppendLines(l);

    return m;
}

Linemesh Linemesh::Rectangle(glm::vec2 size, glm::vec3 pos)
{
    Linemesh m = Rectangle(size);

    for (Vertex &v : m.vertices)
    {
        v.position += pos;
    }

    return m;
}

Linemesh Linemesh::Segment(glm::vec3 a, glm::vec3 b)
{
    Linemesh m = Linemesh();

    std::vector<Vertex> v;
    v.reserve(2);

    v.push_back(Vertex(a));
    v.push_back(Vertex(b));

    std::vector<Line> l;
    l.reserve(1);
    
    l.push_back(Line({0, 1}));

    m.AppendVertices(v);
    m.AppendLines(l);

    return m;
}
