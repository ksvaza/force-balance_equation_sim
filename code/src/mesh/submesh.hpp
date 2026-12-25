#pragma once

#include "mesh/mesh.hpp"
#include "geometry/boundingbox.hpp"
#include <vector>

class Submesh
{
private:
    std::size_t vstart = 0;
    std::size_t vcount = 0;

    glm::vec3 translation = glm::vec3();

    Mesh* parent = 0;
public:
    Submesh() = default;
    ~Submesh() = default;

    void BindParent(Mesh &parent, std::size_t vertex_start, std::size_t vertex_count);
    void BindParent(Mesh &parent, glm::vec3 startpos, std::size_t vertex_start, std::size_t vertex_count);

    std::vector<Vertex> GetVertices();
    void UpdateVertices(std::vector<Vertex>& verticies);

    void MoveBy(glm::vec3 direction);
    void MoveTo(glm::vec3 target);

    glm::vec3 GetCentre();
    const BoundingBox GetBoundingBox();

    float GetScale();
    void Scale(float scale, glm::vec3 about);
};
