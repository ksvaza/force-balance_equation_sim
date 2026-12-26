#pragma once


#include "constraints/constraint.hpp"

#include "geometry/boundingbox.hpp"
#include "geometry/ray.hpp"

#include "mesh/trimesh.hpp"
#include "mesh/linemesh.hpp"

#include "physics/pointmass.hpp"

#include "graphics/camera.hpp"


#include <glm/ext/vector_float3.hpp>
#include <vector>

class DynamicObject
{
protected:
    std::vector<PointMass> vertices;
    std::vector<Constraint*> constraints;

    BoundingBox* bounds = 0;

    Trimesh object_mesh = Trimesh();
    Linemesh constraint_mesh = Linemesh();
    void UpdateMesh();

    float mass = 1.0f;

    const int solverIterations = 100;

    void LoadDistanceConstraints(const Linemesh &mesh);
    void LoadVertices(const Trimesh &mesh);

    // Mouse dragging
    // --------------------------------

    glm::vec3 initialGrabPoint = glm::vec3();
    glm::vec3 dragPlaneNormal = glm::vec3();


    void UpdateMouseConstraints(const Triangle &t, glm::vec3 p);
    void UpdateDragPlaneNormal(Camera &camera);

public:
    DynamicObject() = default;
    ~DynamicObject() = default;

    void Delete();

    explicit DynamicObject(const Trimesh &mesh);
    explicit DynamicObject(float mass) : mass(mass) {}
    DynamicObject(const Trimesh &mesh, float mass);

    float GetMass() const;

    void FixVertex(unsigned int i);

    void Deselect();
    bool CheckCollision(Ray &ray);
    void UpdateDrag(Ray &ray, Camera &camera);

    void LoadTrimesh(const Trimesh &mesh);

    void ResetForce();
    void ApplyForce(glm::vec3 f_ext);

    void SetBounds(BoundingBox &bounds);

    void PhysicsUpdate(float dt, int pn);

    void Draw();
    void DrawConstraints();
};
