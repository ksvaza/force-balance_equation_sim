#include "mesh.hpp"

void VertexAccess::BindMesh(Mesh &parent, glm::vec3 startpos, std::size_t vertex_start, std::size_t vertex_count)
{
    this->parent = &parent;
    vstart = vertex_start;
    vcount = vertex_count;
    translation = startpos;
}

void VertexAccess::MoveBy(glm::vec3 direction)
{
    if (!parent) return;
    
    std::vector<Vertex> vv = parent->GetVertices(vstart, vcount);

    for (Vertex &v : vv)
    {
        v.position += direction;
    }

    parent->UpdateVertices(vstart, vv);

    translation += direction;
}

void VertexAccess::MoveTo(glm::vec3 target)
{
    if (!parent) return;

    std::vector<Vertex> vv = parent->GetVertices(vstart, vcount);

    for (Vertex &v : vv)
    {
        v.position += target - translation;
    }

    parent->UpdateVertices(vstart, vv);

    translation = target;
}
