#pragma once

#include "mesh.hpp"

#include <array>

using Face = std::array<unsigned int, 3>;

class Trimesh : public Mesh
{
private:
    std::vector<Face> faces;
    bool faceSizeChanged = true;

public:
    Trimesh() = default;
    Trimesh(std::size_t vertexCount, std::size_t faceCount);
    ~Trimesh() override = default;

    void Delete() override;

    void Rebuild() override;
    void Update() override;
    void Draw() override;
    void Print() override;

    void AppendFace(Face& face);
    bool AppendFaces(std::vector<Face> faces);
    bool AppendMesh(Trimesh& mesh);

    // MeshGenerator
    // ----------------

    static Trimesh Quad(float size);
    static Trimesh Quad(float size, glm::vec3 pos);

    static Trimesh Rectangle(glm::vec2 size);
    static Trimesh Rectangle(glm::vec2 size, glm::vec3 pos);

    // not implemented
        static Trimesh Quad(float size, glm::vec3 pos, glm::vec3 normal);
    // --------
};
