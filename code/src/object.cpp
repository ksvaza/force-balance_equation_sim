#include "object.hpp"

#include "distance_constraint.hpp"
#include "linemesh.hpp"
#include "mesh.hpp"
#include "pointmass.hpp"
#include "trimesh.hpp"

#include <cstddef>
#include <glm/ext/vector_float3.hpp>
#include <glm/geometric.hpp>
#include <vector>


DynamicObject::DynamicObject(const Trimesh &mesh)
{
    LoadTrimesh(mesh);
}

DynamicObject::DynamicObject(const Trimesh &mesh, float mass)
{
    LoadTrimesh(mesh);

    for (PointMass &v : vertices) v.SetMass(mass / (float)vertices.size());
}

void DynamicObject::Delete()
{
    mesh.Delete();
    constraint_mesh.Delete();
}

bool DynamicObject::ConstraintExists(Line link)
{
    for (DistanceConstraint &c : constraints)
    {
        std::vector<unsigned int> I = c.GetIndices();
        if (I.size() == c.GetCardinality())
        {
            if (((I[0] == link[0]) && (I[1] == link[1])) || ((I[0] == link[1]) && (I[1] == link[0]))) return true;
        }
    }

    return false;
}

void DynamicObject::GenerateConstraintMesh(const Trimesh &mesh) // vrbt kkad uz MeshUtils kā Tri->Line funkc pārlikt 
{
    constraint_mesh = Linemesh();
    constraints.clear();

    const std::vector<Vertex> &vs = mesh.GetVertices();
    constraint_mesh.AppendVertices(vs);
    for (const Triangle &t : mesh.GetTriangles())
    {
        Line ls[3] =
        {
            {t[0], t[1]},
            {t[1], t[2]},
            {t[2], t[0]}
        };

        for (Line &l : ls) if (!ConstraintExists(l))
        {
            constraint_mesh.AppendLine(l);
            constraints.push_back
            (
                DistanceConstraint
                (
                    {l[0], l[1]},
                    glm::distance(vs[l[0]].position, vs[l[1]].position),
                    0.1f
                )
            );
        }
    }
}

void DynamicObject::LoadVertices(const Trimesh &mesh)
{
    std::size_t N = mesh.GetVertexCount();

    vertices.clear();
    vertices.reserve(N);
    for (const Vertex &v : mesh.GetVertices())
    {
        vertices.push_back(PointMass(v.position));
    }
}

void DynamicObject::LoadTrimesh(const Trimesh &mesh)
{
    this->mesh = mesh;

    LoadVertices(mesh);
    GenerateConstraintMesh(mesh);
}

void DynamicObject::ResetForce()
{
    for (PointMass &v : vertices)
    {
        v.ResetForce();
    }
}

void DynamicObject::ApplyForce(glm::vec3 f_ext)
{
    for (PointMass &v : vertices)
    {
        v.f_ext += f_ext / (float)vertices.size();
    }
}

void DynamicObject::SetBounds(BoundingBox &bounds)
{
    this->bounds = &bounds;
}

void DynamicObject::PhysicsUpdate(float dt, int pn)
{
    (void)pn;

    if (vertices.size() <= 0) return;

    for (PointMass &v : vertices)
    {
        v.UpdateVelocity(dt);
        //      v <- v + dt*w*f_ext
    }

    // dampVelocities()

    for (PointMass &v : vertices)
    {
        v.UpdateEstimatedPosition(dt);
        //      p <- x + dt*v
    }

    for (int i = 0; i < solverIterations; i++) 
    {
        for (Constraint &c : constraints) c.ProjectConstraint(vertices, solverIterations);

        if (bounds) for (PointMass &p : vertices)
        {
            if (p.p.x > bounds->max.x) p.p.x = bounds->max.x;
            if (p.p.x < bounds->min.x) p.p.x = bounds->min.x;

            if (p.p.y > bounds->max.y) p.p.y = bounds->max.y;
            if (p.p.y < bounds->min.y) p.p.y = bounds->min.y;

            if (p.p.z > bounds->max.z) p.p.z = bounds->max.z;
            if (p.p.z < bounds->min.z) p.p.z = bounds->min.z;
        }
    }

    
    
    for (PointMass &v : vertices)
    {
        v.UpdatePosition(dt);
        //      v <- (p - x)/dt
        //      x <- p
    }

    // velocityUpdate()
}

void DynamicObject::Draw()
{
    if (vertices.size() != mesh.GetVertexCount()) return;

    std::vector<Vertex> v = mesh.GetVertices();

    for (std::size_t i = 0; i < vertices.size(); i++)
    {
        v[i].position = vertices[i].x;
    }

    mesh.UpdateVertices(0, v);

    mesh.Draw();
}

void DynamicObject::DrawConstraints()
{
    if (vertices.size() != constraint_mesh.GetVertexCount()) return;

    std::vector<Vertex> v = constraint_mesh.GetVertices();

    for (std::size_t i = 0; i < vertices.size(); i++)
    {
        v[i].position = vertices[i].x;
    }

    constraint_mesh.UpdateVertices(0, v);

    constraint_mesh.Draw();
}
