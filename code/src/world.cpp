#include "world.hpp"
#include "mesh.hpp"
#include "window.hpp"
#include <cstdio>
#include <glad/glad.h>
#include <cmath>
#include <glm/detail/qualifier.hpp>


void PointMass::New(glm::vec3 pos, float mass)
{
    this->mass = mass;
    this->position = pos;
}

void BoundingBox::Create(glm::vec3 centre, glm::vec3 size)
{
    this->boundingBoxB = centre - size / glm::vec3(2.0f);
    this->boundingBoxT = centre + size / glm::vec3(2.0f);
}

World::~World()
{
    points.clear();
}

void World::Delete()
{
    mesh.Delete();
}

void World::AddPointMass(PointMass &point)
{
    points.push_back(point);
}

void World::PopulateDefault()
{
    PointMass a, b, c, d;
    a.New(glm::vec3(0.0f, 0.0f, 0.0f), 1.0f);
    b.New(glm::vec3(-sqrt(3) / 2.0f, 0.5f, 0.0f), 1.0f);
    c.New(glm::vec3(sqrt(3) / 2.0f, 0.5f, 0.0f), 1.0f);
    d.New(glm::vec3(0.0f, -1.0f, 0.0f), 1.0f);

    points.push_back(a);
    points.push_back(b);
    points.push_back(c);
    points.push_back(d);

    bounds.Create(glm::vec3(0.0f), glm::vec3(5.0f, 3.0f, 0.0f));
}

void World::Initialize()
{
    PopulateDefault();
    pointcountscreenshot = points.size();
    for (std::size_t i = 0; i < pointcountscreenshot; i++)
    {
        Mesh temp = Mesh::Quad(0.2f, points.at(i).position);
        mesh.AppendMesh(temp);
    }
    mesh.Rebuild();
    mesh.Print();


    //mesh.Create(const Vertex *vertices, int vertexCount, const unsigned int *indices, int indexCount)
}

void World::BoundPoint(PointMass &p)
{
    if (p.position.x > bounds.boundingBoxT.x) p.position.x = bounds.boundingBoxT.x;
    if (p.position.x < bounds.boundingBoxB.x) p.position.x = bounds.boundingBoxB.x;

    if (p.position.y > bounds.boundingBoxT.y) p.position.y = bounds.boundingBoxT.y;
    if (p.position.y < bounds.boundingBoxB.y) p.position.y = bounds.boundingBoxB.y;

    if (p.position.z > bounds.boundingBoxT.z) p.position.z = bounds.boundingBoxT.z;
    if (p.position.z < bounds.boundingBoxB.z) p.position.z = bounds.boundingBoxB.z;
}

void World::PhysicsUpdate(float deltaTime)
{
    (void)deltaTime;

    for (/*const*/PointMass &p : points)
    {
        BoundPoint(p);
    }
}

void World::Draw(Window &window)
{
    (void)window;
    mesh.Draw();
}
