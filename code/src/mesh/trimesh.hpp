#pragma once

#include "mesh/mesh.hpp"

#include <array>

using Triangle = std::array<unsigned int, 3>;

class Trimesh : public Mesh
{
private:
    std::vector<Triangle> triangles;
    bool triangleSizeChanged = true;

public:
    Trimesh() = default;
    Trimesh(std::size_t vertexCount, std::size_t triangleCount);
    ~Trimesh() override = default;

    void Delete() override;

    void Rebuild() override;
    void Update() override;
    void Draw() override;
    void Print() override;

    std::size_t GetTriangleCount() const;
    const std::vector<Triangle>& GetTriangles() const;

    void AppendTriangle(Triangle& triangle);
    bool AppendTriangles(std::vector<Triangle> triangles);
    bool AppendMesh(Trimesh& mesh);

    // MeshGenerator
    // ----------------

    static Trimesh Quad(float size);
    static Trimesh Quad(float size, glm::vec3 pos);

    static Trimesh Rectangle(glm::vec2 size);
    static Trimesh Rectangle(glm::vec2 size, glm::vec3 pos);

    static Trimesh Hexagon(float edge, glm::vec3 pos = glm::vec3());

    static Trimesh Cloth(glm::vec2 size, unsigned int w, unsigned int h, glm::vec3 pos = glm::vec3());

    // not implemented
        static Trimesh Quad(float size, glm::vec3 pos, glm::vec3 normal);
    // --------
};
