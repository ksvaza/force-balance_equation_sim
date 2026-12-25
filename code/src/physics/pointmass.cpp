#include "physics/pointmass.hpp"

#include <stdio.h>

PointMass::PointMass(bool fixed)
{
    if (fixed) Fix();
}

PointMass::PointMass(bool fixed, float radius)
{
    if (fixed) Fix();
    this->radius = radius;
}

PointMass::PointMass(glm::vec3 x)
{
    this->x = x;
}

PointMass::PointMass(glm::vec3 x, bool fixed)
{
    this->x = x;
    if (fixed) Fix();
}

PointMass::PointMass(glm::vec3 x, float mass)
{
    this->x = x;
    SetMass(mass);
}

PointMass::PointMass(glm::vec3 x, float mass, bool fixed)
{
    this->x = x;
    SetMass(mass);
    if (fixed) Fix();
}

float PointMass::GetMass()
{
    return mass;
}

void PointMass::SetMass(float mass)
{
    this->mass = mass;
    w = 1.0f / mass;
}

float PointMass::GetInverseMass()
{
    return w;
}

bool PointMass::IsFixed()
{
    return w == 0.0f;
}
void PointMass::Fix()
{
    w = 0.0f;
    v = glm::vec3(0.0f);
}

void PointMass::ResetForce()
{
    f_ext = glm::vec3(0.0f);
}

void PointMass::UpdateVelocity(float dt)
{
    v = v + dt * w * f_ext;
}

void PointMass::UpdateEstimatedPosition(float dt)
{
    p = x + v * dt;
}

void PointMass::UpdatePosition(float dt)
{
    v = (p - x) / dt;
    x = p;
}

void PointMass::Print()
{
    printf("\nPoint (mass=%f, charge=%f, fixed=%s, radius=%f) \n", mass, charge, IsFixed() ? "true" : "false", radius);
    printf("\tpos=(%f, %f, %f)\n", x.x, x.y, x.z);
    printf("\tvel=(%f, %f, %f)\n", v.x, v.y, v.z);
    printf("\tfor=(%f, %f, %f)\n", f_ext.x, f_ext.y, f_ext.z);
}
