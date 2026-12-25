#include "world.hpp"

#include "geometry/boundingbox.hpp"
#include "platform/inputs.hpp"
#include "mesh/linemesh.hpp"
#include "physics/object.hpp"
#include "physics/pointmass.hpp"
#include "graphics/shader.hpp"
#include "physics/spring.hpp"
#include "mesh/trimesh.hpp"
#include "platform/window.hpp"

#include <cstdio>
#include <glad/glad.h>
#include <cmath>
#include <glm/detail/qualifier.hpp>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/ext/vector_float2.hpp>
#include <glm/ext/vector_float3.hpp>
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

    for (DynamicObject &o : objects) o.Delete();
    
    pointtex.Delete();
}

void World::AddPointMass(PointMass &point) // very fake and static
{
    points.push_back(point);
}

bool World::CheckForTargets()
{
    mouseTargets.clear();
    Ray r = Ray(glm::vec3(PixelToWorldSpace(Inputs::GetMousePosition()), 0.0f));

    for (PointMass &p : points) if (&p != mousePoint && p.CheckCollision(r))
    {
        mouseTargets.push_back(&p);
    }

    return mouseTargets.size() > 0;
}

void World::PopulateDefault()
{
    PointMass
        a(glm::vec3(0.0f, 0.0f, 0.0f), 0.2f, false),
        b(glm::vec3(-sqrt(3) / 2.0f, 0.5f, 0.0f), 0.2f),
        c(glm::vec3(sqrt(3) / 2.0f, 0.5f, 0.0f), 0.2f),
        d(glm::vec3(0.0f, -1.0f, 0.0f), 0.2f),
        mp(true, 0.01f);
    ;

    points.reserve(4 + 1);
    points.push_back(mp);
    points.push_back(a);
    points.push_back(b);
    points.push_back(c);
    points.push_back(d);

    mousePoint = &points[0];

    Spring
        s1(points[1], points[2], 1.0f, 100.0f, 1.0f),
        s2(points[1], points[3], sqrtf(2), 100.0f, 1.0f),
        s3(points[1], points[4], 1.0f, 100.0f, 1.0f),
        s4(points[2], points[3], 1.0f, 100.0f, 1.0f),
        s5(points[2], points[4], sqrtf(2), 100.0f, 1.0f),
        s6(points[3], points[4], 1.0f, 100.0f, 1.0f),
        ms(0.0f, 100.0f, 10.0f);
    ;

    springs.reserve(6 + 1);
    springs.push_back(ms);
    springs.push_back(s1);
    springs.push_back(s2);
    springs.push_back(s3);
    springs.push_back(s4);
    springs.push_back(s5);
    springs.push_back(s6);

    mouseSpring = &springs[0];
    mouseSpring->LinkPointA(*mousePoint);


    bounds.CreateCentre(glm::vec3(0.0f), glm::vec3(5.0f, 3.0f, 0.0f));

    Trimesh tm = Trimesh::Cloth(glm::vec2(1.5f), 5, 5);
    Trimesh tm2 = Trimesh::Hexagon(0.75f, glm::vec3(-1.0f, 0.0f, 0.0f));
    DynamicObject
        o(tm, 0.5f),
        o2(tm2, 0.5f)
    ;
    o.FixVertex(0);
    o.FixVertex(4);
    o.SetBounds(bounds);
    o2.SetBounds(bounds);
    objects.push_back(o);
    objects.push_back(o2);
}

bool World::Initialize(Window &window)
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
        Trimesh ttemp = Trimesh::Quad(p.radius * 2.0f, p.x);
        Linemesh ltemp = Linemesh::Quad(p.radius * 2.0f, p.x);

        Submesh sb, sc;
        sb.BindParent(pointMesh, p.x, pointMesh.GetVertexCount(), 4);
        pointMesh.AppendMesh(ttemp);

        sc.BindParent(boundMesh, p.x, boundMesh.GetVertexCount(), 4);
        boundMesh.AppendMesh(ltemp);

        p.submeshes.reserve(2);
        p.submeshes.push_back(sb);
        p.submeshes.push_back(sc);

        p.boundingbox = sb.GetBoundingBox();
    }
    for (Spring &s : springs)
    {
        Linemesh ltemp;
        if (s.IsPointALinked() && s.IsPointBLinked()) ltemp = Linemesh::Segment(s.GetPointA().x, s.GetPointB().x);
        else if (!s.IsPointALinked()) ltemp = Linemesh::Segment(s.GetPointB().x, s.GetPointB().x);
        else if (!s.IsPointBLinked()) ltemp = Linemesh::Segment(s.GetPointA().x, s.GetPointA().x);
        else continue;
        

        Submesh sm;
        sm.BindParent(boundMesh, boundMesh.GetVertexCount(), 2);
        boundMesh.AppendMesh(ltemp);

        s.submeshes.push_back(sm);
    }

    Linemesh wb = Linemesh::Rectangle(glm::vec2(bounds.max - bounds.GetCentre()) * glm::vec2(2.0f), bounds.GetCentre());
    boundMesh.AppendMesh(wb);

    pointMesh.Rebuild();
    boundMesh.Rebuild();

    this->window = &window;

    return true;
}

void World::BoundPoint(PointMass &p)
{
    float x = p.x.x, y = p.x.y;
    if (p.x.x > bounds.max.x) p.x.x = bounds.max.x;
    if (p.x.x < bounds.min.x) p.x.x = bounds.min.x;

    if (p.x.y > bounds.max.y) p.x.y = bounds.max.y;
    if (p.x.y < bounds.min.y) p.x.y = bounds.min.y;

    if (p.x.z > bounds.max.z) p.x.z = bounds.max.z;
    if (p.x.z < bounds.min.z) p.x.z = bounds.min.z;

    if (p.x.x != x) p.v.x = 0;
    if (p.x.y != y) p.v.y = 0;
}

void World::PhysicsUpdate(float deltaTime)
{
    if (mouseSpring)
    {
        if (Inputs::MouseButtonPressed(0) && CheckForTargets())
        {
            mouseSpring->LinkPointB(*mouseTargets[0]);
        }
        else if (Inputs::MouseButtonReleased(0))
        {
            mouseSpring->UnlinkPointB();
            mouseTargets.clear();
        }

        if (mousePoint && mouseSpring->IsPointBLinked())
        {
            mousePoint->x = glm::vec3(PixelToWorldSpace(Inputs::GetMousePosition()), 0);
        }
    }

    { // mouse thingies with DynamicObject
        static bool isDragging = false;
        if (Inputs::MouseButtonPressed(0))
        {
            Ray ray = Ray(glm::vec3(PixelToWorldSpace(Inputs::GetMousePosition()), 0.0f));
            for (DynamicObject &o : objects) if (o.CheckCollision(ray))
            {
                isDragging = true;
                break;
            }
        }
        else if (Inputs::MouseButtonReleased(0))
        {
            for (DynamicObject &o : objects) o.Deselect();
            isDragging = false;
        }

        if (isDragging)
        {
            Ray ray = Ray(glm::vec3(PixelToWorldSpace(Inputs::GetMousePosition()), 0.0f));
            for (DynamicObject &o : objects) o.UpdateDrag(ray);
        }
    }

    static glm::vec3 last = glm::vec3(PixelToWorldSpace(Inputs::GetMousePosition()), 0.0f);
    glm::vec3 cur = glm::vec3(PixelToWorldSpace(Inputs::GetMousePosition()), 0.0f);

    for (PointMass &p : points)
    {
        p.ResetForce();
        p.f_ext += glm::vec3(0.0f, -9.81f * p.GetMass(), 0.0f);
    }

    for (Spring &s : springs)
    {
        s.ApplyForces();
    }

    for (PointMass &p : points)
    {
        p.StepPosition(deltaTime);

        BoundPoint(p);
    }

    for (DynamicObject &o : objects)
    {
        o.ResetForce();

        o.ApplyForce(glm::vec3(0.0f, 9.81f * o.GetMass(), 0.0f));

        o.PhysicsUpdate(deltaTime, 1);
    }

    last = cur;
}

void World::Draw()
{
    if (!window) return;
    Window &w = *window;

    // Update Submeshes
    // ----------------------------------------------------------------

    for (PointMass &p : points) p.UpdateSubmeshes();
    for (Spring &s : springs) s.UpdateSubmeshes();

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
        glm::ortho(scale * w.AspectRatio(), -scale * w.AspectRatio(), -scale, scale, 0.1f, 10.0f)
    );
    sh.SetMat4("model", glm::translate(glm::mat4(1.0f), glm::vec3()));

    pointtex.Bind(0);
    pointMesh.Draw();
    for (DynamicObject &o : objects)
    {
        o.Draw();
    }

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
        glm::ortho(scale * w.AspectRatio(), -scale * w.AspectRatio(), -scale, scale, 0.1f, 10.0f)
    );
    sg.SetMat4("model", glm::translate(glm::mat4(1.0f), glm::vec3()));
    sg.SetVec3("colour", glm::vec3(0.0f, 1.0f, 0.0f));

    boundMesh.Draw();

    sg.SetVec3("colour", glm::vec3(1.0f, 0.0f, 0.0f));
    for (DynamicObject &o : objects)
    {
        o.DrawConstraints();
    }
}

// Conversions
// --------------------------------------------------------------------------------------------------------------------------------

glm::vec2 World::PixelToScreenSpace(glm::vec2 pixel)
{
    if (!window) return {};
    Window &w = *window;

    return glm::vec2
    (
        (pixel.x - ((float)w.width / 2.0f)) * 2.0f / (float)w.width,
        (pixel.y - ((float)w.height / 2.0f)) * 2.0f / (float)w.height
    );
}

glm::vec2 World::PixelToScreenSpace(glm::vec2 pixel, bool delta)
{
    if (!window) return {};
    Window &w = *window;

    if (!delta) return glm::vec2
    (
        (pixel.x - ((float)w.width / 2.0f)) * 2.0f / (float)w.width,
        (pixel.y - ((float)w.height / 2.0f)) * 2.0f / (float)w.height
    );
    else return glm::vec2
    (
        pixel.x / (float)w.width,
        pixel.y / (float)w.height
    );
}

glm::vec2 World::ScreenToWorldSpace(glm::vec2 screen)
{
    if (!window) return {};
    Window &w = *window;

    return glm::vec2(screen.x * scale * w.AspectRatio(), screen.y * scale);
}

glm::vec2 World::ScreenToWorldSpace(glm::vec2 screen, bool delta)
{
    if (!window) return {};
    Window &w = *window;

    (void)delta;
    return glm::vec2(screen.x * scale * w.AspectRatio(), screen.y * scale);
}

glm::vec2 World::PixelToWorldSpace(glm::vec2 pixel)
{
    return ScreenToWorldSpace(PixelToScreenSpace(pixel));
}

glm::vec2 World::PixelToWorldSpace(glm::vec2 pixel, bool delta)
{
    return ScreenToWorldSpace(PixelToScreenSpace(pixel, delta), delta);
}
