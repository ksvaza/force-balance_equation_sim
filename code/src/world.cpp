#include "world.hpp"

#include "boundingbox.hpp"
#include "linemesh.hpp"
#include "shader.hpp"
#include "trimesh.hpp"
#include "window.hpp"

#include <cstdio>
#include <glad/glad.h>
#include <cmath>
#include <glm/detail/qualifier.hpp>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/gtc/matrix_transform.hpp>

World::~World()
{
    points.clear();
}

void World::Delete()
{
    pointMesh.Delete();
    boundMesh.Delete();

    pointShader.Delete();
    boundShader.Delete();
    
    pointtex.Delete();
}

void World::AddPointMass(PointMass &point) // very fake and static
{
    points.push_back(point);
}

void World::PopulateDefault()
{
    PointMass
        a(glm::vec3(0.0f, 0.0f, 0.0f), 1.0f),
        b(glm::vec3(-sqrt(3) / 2.0f, 0.5f, 0.0f), 1.0f),
        c(glm::vec3(sqrt(3) / 2.0f, 0.5f, 0.0f), 1.0f),
        d(glm::vec3(0.0f, -1.0f, 0.0f), 1.0f)
    ;

    points.push_back(a);
    points.push_back(b);
    points.push_back(c);
    points.push_back(d);

    bounds.CreateCentre(glm::vec3(0.0f), glm::vec3(5.0f, 3.0f, 0.0f));
}

bool World::Initialize()
{
    if (pointShader.Create("res/shaders/world.vert", "res/shaders/world.frag") != 0)
    {
        return false;
    }

    if (boundShader.Create("res/shaders/bb.vert", "res/shaders/bb.frag") != 0)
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
        Trimesh ttemp = Trimesh::Quad(0.2f, p.position);
        Linemesh ltemp = Linemesh::Quad(0.2f, p.position);

        Submesh sb, sc;
        sb.BindParent(pointMesh, p.position, pointMesh.GetVertexCount(), 4);
        pointMesh.AppendMesh(ttemp);

        sc.BindParent(boundMesh, p.position, boundMesh.GetVertexCount(), 4);
        boundMesh.AppendMesh(ltemp);

        p.submeshes.reserve(2);
        p.submeshes.push_back(sb);
        p.submeshes.push_back(sc);

        p.boundingbox = sb.GetBoundingBox();
    }
    pointMesh.Rebuild();
    boundMesh.Rebuild();

    return true;
}

void World::BoundPoint(PointMass &p)
{
    if (p.position.x > bounds.max.x) p.position.x = bounds.max.x;
    if (p.position.x < bounds.min.x) p.position.x = bounds.min.x;

    if (p.position.y > bounds.max.y) p.position.y = bounds.max.y;
    if (p.position.y < bounds.min.y) p.position.y = bounds.min.y;

    if (p.position.z > bounds.max.z) p.position.z = bounds.max.z;
    if (p.position.z < bounds.min.z) p.position.z = bounds.min.z;
}

void World::PhysicsUpdate(float deltaTime)
{
    static float acc = 0;

    for (PointMass &p : points)
    {
        glm::vec3 start = p.position;
        
        // dariit fiizku

        BoundPoint(p);

        if (p.position != start) for (Submesh& s : p.submeshes) s.MoveTo(p.position);
    }

    acc += deltaTime;
    if (acc >= 2)
    {
        pointMesh.Print();
        printf("pos.y=%f\n", points.at(2).position.y);
        acc = 0.0f;
    }
}

void World::Draw(Window &window)
{
    const float scale = 2.0f;

    // Draw points
    // ----------------------------------------------------------------

    Shader &sh = pointShader;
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
    pointMesh.Draw();

    // Draw point bounding boxes
    // ----------------------------------------------------------------

    Shader &sg = boundShader;
    sg.Use();
    sg.SetMat4
    (
        "view",
        glm::lookAt(glm::vec3(0.0f, 0.0f, -1.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f))
    );
    sg.SetMat4
    (
        "projection",
        glm::ortho(-scale * window.AspectRatio(), scale * window.AspectRatio(), -scale, scale, 0.1f, 10.0f)
    );
    sg.SetMat4("model", glm::translate(glm::mat4(1.0f), glm::vec3()));

    boundMesh.Draw();
}

// Conversions
// --------------------------------------------------------------------------------------------------------------------------------

static glm::vec2 WorldToScreenSpace(glm::vec2 world)
{
    return {};
}
static glm::vec2 ScreenToWorldSpace(glm::vec2 screen)
{
    return {};
}
