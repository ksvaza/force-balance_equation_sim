#include "world.hpp"

#include "geometry/boundingbox.hpp"
#include "platform/inputs.hpp"
#include "mesh/linemesh.hpp"
#include "physics/object.hpp"
#include "graphics/shader.hpp"
#include "mesh/trimesh.hpp"
#include "platform/window.hpp"

#include <glad/glad.h>
#include <glm/detail/qualifier.hpp>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/ext/vector_float2.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/trigonometric.hpp>

void World::Delete()
{
    boundMesh.Delete();

    pointShader.Delete();
    boundShader.Delete();

    for (DynamicObject &o : objects) o.Delete();
    
    pointtex.Delete();
}

void World::PopulateDefault()
{
    bounds.CreateCentre(glm::vec3(0.0f), glm::vec3(5.0f, 3.0f, 0.0f));

    Trimesh tm = Trimesh::Cloth(glm::vec2(1.5f), 7, 7);
    Trimesh tm2 = Trimesh::Hexagon(0.75f, glm::vec3(-1.0f, 0.0f, 0.0f));
    DynamicObject
        o(tm, 0.5f),
        o2(tm2, 0.5f)
    ;
    o.FixVertex(0);
    o.FixVertex(6);
    o.SetBounds(bounds);
    o2.SetBounds(bounds);
    objects.push_back(o);
    objects.push_back(o2);
}

bool World::Initialize(Window &window)
{
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(1.0f, 1.0f);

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

    Linemesh wb = Linemesh::Rectangle(glm::vec2(bounds.max - bounds.GetCentre()) * glm::vec2(2.0f), bounds.GetCentre());
    boundMesh.AppendMesh(wb);

    boundMesh.Rebuild();

    float fovy = glm::radians(45.0f);
    camera = Camera(window, fovy, scale / glm::tan(fovy / 2.0f), glm::vec3());

    this->window = &window;

    return true;
}

void World::PhysicsUpdate(float deltaTime)
{
    { // Dynamic object dragging.
        static bool isDragging = false;
        if (Inputs::MouseButtonPressed(0))
        {
            Ray ray = Ray::MouseRay(PixelToScreenSpace(Inputs::GetMousePosition()), camera); //Ray(glm::vec3(PixelToWorldSpace(Inputs::GetMousePosition()), 0.0f));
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
            Ray ray = Ray::MouseRay(PixelToScreenSpace(Inputs::GetMousePosition()), camera); //Ray(glm::vec3(PixelToWorldSpace(Inputs::GetMousePosition()), 0.0f));
            for (DynamicObject &o : objects) o.UpdateDrag(ray, camera);
        }
    }

    for (DynamicObject &o : objects)
    {
        o.ResetForce();

        o.ApplyForce(glm::vec3(0.0f, 9.81f * o.GetMass(), 0.0f));

        o.PhysicsUpdate(deltaTime, 1);
    }
}

void World::Draw()
{
    if (!window) return;
    //Window &w = *window;

    // Input handling
    // ----------------------------------------------------------------

    camera.Zoom(Inputs::GetMouseScroll());
    if (Inputs::MouseButtonDown(1)) camera.Orbit(Inputs::GetMouseDelta());

    camera.UpdateMatricies();

    // Draw objects
    // ----------------------------------------------------------------

    Shader &sh = pointShader;
    sh.Use();
    sh.SetInt("diffuseTexture", 0);
    sh.SetMat4("view", camera.GetViewMatrix());
    sh.SetMat4("projection", camera.GetProjectionMatrix());
    sh.SetMat4("model", glm::translate(glm::mat4(1.0f), glm::vec3()));

    pointtex.Bind(0);
    for (DynamicObject &o : objects)
    {
        o.Draw();
    }

    // Draw world bounds and constraints
    // ----------------------------------------------------------------

    Shader &sg = boundShader;
    sg.Use();
    sg.SetMat4("view", camera.GetViewMatrix());
    sg.SetMat4("projection", camera.GetProjectionMatrix());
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
