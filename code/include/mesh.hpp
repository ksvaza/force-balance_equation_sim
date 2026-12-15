#pragma once
#include "shader.hpp"
#include <array>
#include <cstddef>
#include <glm/glm.hpp>
#include <optional>
#include <vector>

class Vertex
{
public:
    Vertex() = default;
    Vertex(glm::vec3 position);
    Vertex(glm::vec3 position, glm::vec3 normal);
    Vertex(glm::vec3 position, glm::vec2 texCoord);
    Vertex(glm::vec3 position, glm::vec3 normal, glm::vec2 texCoord);
    ~Vertex() {};

    glm::vec3 position = glm::vec3();
    glm::vec3 normal = glm::vec3();
    glm::vec2 texCoord = glm::vec3();
};

using Face = std::array<unsigned int, 3>;

class Mesh
{
private:
    std::vector<Vertex> vertices;
    std::vector<Face> faces;
    bool vertexSizeChanged = true;
    bool verticesChanged = false;
    bool faceSizeChanged = true;

    unsigned int vao = 0;
    unsigned int vbo = 0;
    unsigned int ebo = 0;
    std::size_t indexCount = 0;

    std::optional<Shader> customShader = std::nullopt;

public:
    Mesh() = default;
    Mesh(std::size_t vertexCount, std::size_t faceCount);

    void Delete();

    void SetCustomShader(std::optional<Shader> shader);
    void Rebuild();
    void Update();
    void Draw();
    void Print();

    std::size_t GetVertexCount();
    const std::vector<Vertex>& GetVertices();
    std::vector<Vertex> GetVertices(std::size_t offset, std::size_t count);

    void UpdateVertices(std::size_t offset, const std::vector<Vertex>& update);

    void AppendVertex(Vertex& vertex);
    void AppendFace(Face& face);
    bool AppendVertices(std::vector<Vertex> vertices);
    bool AppendFaces(std::vector<Face> faces);
    bool AppendMesh(Mesh& mesh);

    // deprecated
        void Create(const Vertex* vertices, int vertexCount, const unsigned int* indices, int indexCount);
    // --------

    // MeshGenerator
private:
    // deprecated
        static void AddQuad(Vertex* vertices, unsigned int* indices, int quad, glm::vec3 normal, float size, float textureRepeat);
    // --------
public:
    static Mesh Quad(float size);
    static Mesh Quad(float size, glm::vec3 pos);
    // not implemented
        static Mesh Quad(float size, glm::vec3 pos, glm::vec3 normal);
    // --------

    // deprecated
        static void GenerateCube(Mesh* mesh, float size);
        static void GeneratePlane(Mesh* mesh, float size, float textureRepeat);
        static void GenerateQuad(Mesh* mesh, float size, float textureRepeat, glm::vec3 normal);
    // --------
};

class VertexAccess
{
private:
    std::size_t vstart = 0;
    std::size_t vcount = 0;

    glm::vec3 translation = glm::vec3();

    Mesh* parent = 0;

public:
    VertexAccess() = default;
    ~VertexAccess() = default;

    void BindMesh(Mesh &parent, glm::vec3 startpos, std::size_t vertex_start, std::size_t vertex_count);

    void MoveBy(glm::vec3 direction);
    void MoveTo(glm::vec3 target);
};

