#include "geometry/boundingbox.hpp"

#include "mesh/submesh.hpp"

#include <cfloat>
#include <glm/geometric.hpp>

void Submesh::BindParent(Mesh &parent, std::size_t vertex_start, std::size_t vertex_count)
{
    this->parent = &parent;
    vstart = vertex_start;
    vcount = vertex_count;
}

void Submesh::BindParent(Mesh &parent, glm::vec3 startpos, std::size_t vertex_start, std::size_t vertex_count)
{
    this->parent = &parent;
    vstart = vertex_start;
    vcount = vertex_count;
    translation = startpos;
}

std::vector<Vertex> Submesh::GetVertices()
{
    if (!parent) return {};

    return parent->GetVertices(vstart, vcount);
}

void Submesh::UpdateVertices(std::vector<Vertex>& verticies)
{
    if (!parent) return;

    if (verticies.size() > vcount) verticies.resize(vcount);

    parent->UpdateVertices(vstart, verticies);
}

void Submesh::MoveBy(glm::vec3 direction)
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

void Submesh::MoveTo(glm::vec3 target)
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


glm::vec3 Submesh::GetCentre()
{
    if (!parent) return {};

    std::vector<Vertex> vv = parent->GetVertices(vstart, vcount);
    if (vv.size() <= 0) return {};

    glm::vec3 running = glm::vec3();
    for (Vertex &v : vv)
    {
        running += v.position;
    }
    running = running * glm::vec3(1.0f / vv.size());

    return running;
}

const BoundingBox Submesh::GetBoundingBox()
{
    if (!parent) return {};

    std::vector<Vertex> vv = parent->GetVertices(vstart, vcount);

    glm::vec3 min = glm::vec3(FLT_MAX), max = glm::vec3(-FLT_MAX);
    for (Vertex &v : vv)
    {
        if (v.position.x < min.x) min.x = v.position.x;
        if (v.position.x > max.x) max.x = v.position.x;

        if (v.position.y < min.y) min.y = v.position.y;
        if (v.position.y > max.y) max.y = v.position.y;

        if (v.position.z < min.z) min.z = v.position.z;
        if (v.position.z > max.z) max.z = v.position.z;
    }

    BoundingBox b = BoundingBox();
    b.CreateMinMax(min, max);

    return b;
}

float Submesh::GetScale()
{
    if (!parent) return {};

    std::vector<Vertex> vv = parent->GetVertices(vstart, vcount);

    glm::vec3 c = GetCentre();

    float scale = 0.0f;
    for (Vertex &v : vv)
    {
        float d = glm::distance(c, v.position);
        if (d > scale) scale = d;
    }

    return scale;
}

void Submesh::Scale(float scale, glm::vec3 about)
{
    if (!parent) return;

    std::vector<Vertex> vv = parent->GetVertices(vstart, vcount);

    for (Vertex &v : vv)
    {
        v.position -= about;
        v.position *= scale;
        v.position += about;
    }

    parent->UpdateVertices(vstart, vv);
}
