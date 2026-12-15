#include "world.hpp"
#include "mesh.hpp"
#include "shader.hpp"
#include "window.hpp"
#include <cstdio>
#include <glad/glad.h>
#include <cmath>
#include <glm/detail/qualifier.hpp>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/gtc/matrix_transform.hpp>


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
    worldShader.Delete();
    pointtex.Delete();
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

bool World::Initialize()
{
    if (worldShader.Create("res/shaders/world.vert", "res/shaders/world.frag") != 0)
    {
        return false;
    }

    if (pointtex.Load("res/textures/logo_ikona.png") != 0)
    {
        // do nothing ig
    }

    PopulateDefault();
    pointcountscreenshot = points.size();
    for (PointMass &p : points)
    {
        Mesh temp = Mesh::Quad(0.2f, p.position);
        p.vaccess.BindMesh(mesh, p.position, mesh.GetVertexCount(), 4);
        mesh.AppendMesh(temp);
    }
    mesh.Rebuild();
    mesh.Print();

    return true;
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
    static float acc = 0;

    for (PointMass &p : points)
    {
        glm::vec3 start = p.position;
        
        // dariit fiizku

        BoundPoint(p);

        if (p.position != start) p.vaccess.MoveTo(p.position);
    }

    acc += deltaTime;
    if (acc >= 2)
    {
        mesh.Print();
        printf("pos.y=%f\n", points.at(2).position.y);
        acc = 0.0f;
    }
}

void World::Draw(Window &window)
{
    const float scale = 2.0f;

    Shader &sh = worldShader;
    sh.Use();
    sh.SetInt("diffuseTexture", 0);
    sh.SetMat4
    (
        "view",
        glm::lookAt(glm::vec3(0.0f, 0.0f, -1.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f))
    );
    sh.SetMat4
    (
        "projection",
        glm::ortho(-scale * window.AspectRatio(), scale * window.AspectRatio(), -scale, scale, 0.1f, 10.0f)
    );
    sh.SetMat4("model", glm::translate(glm::mat4(1.0f), glm::vec3()));

    pointtex.Bind(0);
    mesh.Draw();
}
