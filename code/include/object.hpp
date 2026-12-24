#pragma once

#include "boundingbox.hpp"
#include "distance_constraint.hpp"
#include "trimesh.hpp"
#include "linemesh.hpp"
#include "pointmass.hpp"

#include <glm/ext/vector_float3.hpp>
#include <vector>

class DynamicObject
{
protected:
    std::vector<PointMass> vertices;
    std::vector<DistanceConstraint> constraints;

    BoundingBox* bounds = 0;

    Trimesh mesh = Trimesh();
    Linemesh constraint_mesh = Linemesh();
    void UpdateMesh();

    float mass = 1.0f;

    const int solverIterations = 5;

    bool ConstraintExists(Line link);
    void GenerateConstraintMesh(const Trimesh &mesh);
    void LoadVertices(const Trimesh &mesh);

public:
    DynamicObject() = default;
    ~DynamicObject() = default;

    void Delete();

    explicit DynamicObject(const Trimesh &mesh);
    explicit DynamicObject(float mass) : mass(mass) {}
    DynamicObject(const Trimesh &mesh, float mass);

    void LoadTrimesh(const Trimesh &mesh);

    void ResetForce();
    void ApplyForce(glm::vec3 f_ext);

    void SetBounds(BoundingBox &bounds);

    void PhysicsUpdate(float dt, int pn);

    void Draw();
    void DrawConstraints();
};
