#pragma once

#include "physics/pointmass.hpp"

class Spring
{
    PointMass* a = 0;
    PointMass* b = 0;

    float restlen = 1.0f;
    float stiffness = 1.0f;
    float damping = 0.0f;
public:
    Spring() = default;

    explicit Spring(float restlen);
    Spring(float restlen, float stiffness);
    Spring(float restlen, float stiffness, float damping);
    
    Spring(PointMass &a, PointMass &b);
    Spring(PointMass &a, PointMass &b, float restlen);
    Spring(PointMass &a, PointMass &b, float restlen, float stiffness);
    Spring(PointMass &a, PointMass &b, float restlen, float stiffness, float damping);

    ~Spring() = default;

    std::vector<Submesh> submeshes;

    void UpdateSubmeshes();

    void LinkPointA(PointMass &a);
    void LinkPointB(PointMass &b);

    void UnlinkPointA();
    void UnlinkPointB();

    bool IsPointALinked();
    bool IsPointBLinked();

    const PointMass& GetPointA();
    const PointMass& GetPointB();

    float GetLength();
    float GetRestingLength();
    float GetDamping();
    float GetStiffness();

    void ApplyForces();
};
