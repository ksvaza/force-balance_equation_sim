#include "physics/object.hpp"


#include "constraints/distance_constraint.hpp"
#include "constraints/mouse_constraint.hpp"

#include "mesh/linemesh.hpp"
#include "mesh/mesh.hpp"
#include "mesh/meshes.hpp"
#include "mesh/trimesh.hpp"

#include "physics/pointmass.hpp"

#include "graphics/camera.hpp"


#include <array>
#include <cstddef>
#include <glm/detail/qualifier.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/geometric.hpp>
#include <optional>
#include <vector>


DynamicObject::DynamicObject(const Trimesh &mesh)
{
    LoadTrimesh(mesh);
}

DynamicObject::DynamicObject(const Trimesh &mesh, float mass)
{
    LoadTrimesh(mesh);
    this->mass = mass;

    for (PointMass &v : vertices) v.SetMass(mass / (float)vertices.size());
}

void DynamicObject::Delete()
{
    object_mesh.Delete();
    constraint_mesh.Delete();

    for (Constraint* &c : constraints) delete c;
    constraints.clear();

    vertices.clear();
}

void DynamicObject::LoadDistanceConstraints(const Linemesh &mesh)
{
    for (Constraint* &c : constraints) delete c;
    constraints.clear();

    // leave space for three MouseConstraints as well
    constraints.reserve(3 + mesh.GetLineCount());

    for (int i = 0; i < 3; i++)
    {
        MouseConstraint* m = new MouseConstraint(0.85f);
        constraints.push_back(m);
    }

    const std::vector<Vertex> &vs = mesh.GetVertices();
    for (const Line &l : mesh.GetLines())
    {
        DistanceConstraint* d = new DistanceConstraint
        (
            {l[0], l[1]},
            glm::distance(vs[l[0]].position, vs[l[1]].position),
            0.995f
        );
        constraints.push_back(d);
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

void DynamicObject::UpdateMouseConstraints(const Triangle &t, glm::vec3 p)
{
    for (int i = 0; i < 3; i++)
    {
        MouseConstraint* m = ((MouseConstraint*)constraints[i]);
        m->UpdateMousePosition(p);
        m->Activate(vertices, t[i]);
    }

    initialGrabPoint = p;
}

void DynamicObject::UpdateDragPlaneNormal(Camera &camera)
{
    dragPlaneNormal = camera.GetLookDirection();
}

float DynamicObject::GetMass() const
{
    return mass;
}

void DynamicObject::FixVertex(unsigned int i)
{
    if (i < vertices.size()) vertices[i].Fix();
}

void DynamicObject::Deselect()
{
    for (int i = 0; i < 3; i++)
    {
        ((MouseConstraint*)constraints[i])->Deactivate();
    }
}

bool DynamicObject::CheckCollision(Ray &ray)
{
    const std::vector<Vertex> &vs = object_mesh.GetVertices();
    for (const Triangle &t : object_mesh.GetTriangles())
    {
        std::array<glm::vec3, 3> triangle =
        {
            vs[t[0]].position,
            vs[t[1]].position,
            vs[t[2]].position
        };

        std::optional<glm::vec3> p = ray.IntersectsTriangle(triangle);
        if (p)
        {
            UpdateMouseConstraints(t, p.value());
            return true;
        }
    }

    return false;
}

void DynamicObject::UpdateDrag(Ray &ray, Camera &camera)
{
    UpdateDragPlaneNormal(camera);

    for (int i = 0; i < 3; i++)
    {
        if (ray.IntersectsPlane(initialGrabPoint, dragPlaneNormal))
        {
            ((MouseConstraint*)constraints[i])->UpdateMousePosition(ray.IntersectsPlane(initialGrabPoint, dragPlaneNormal).value());
        }
    }
}

void DynamicObject::LoadTrimesh(const Trimesh &mesh)
{
    object_mesh.Delete();
    object_mesh = mesh;

    LoadVertices(mesh);

    constraint_mesh.Delete();
    constraint_mesh = Meshes::TrimeshToLinemesh(mesh);

    LoadDistanceConstraints(constraint_mesh);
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
        for (Constraint* &c : constraints) c->ProjectConstraint(vertices, solverIterations);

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
    if (vertices.size() != object_mesh.GetVertexCount()) return;

    std::vector<Vertex> v = object_mesh.GetVertices();

    for (std::size_t i = 0; i < vertices.size(); i++)
    {
        v[i].position = vertices[i].x;
    }

    object_mesh.UpdateVertices(0, v);

    object_mesh.Draw();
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
