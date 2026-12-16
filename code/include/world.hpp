#pragma once

#include <glm/glm.hpp>
#include <vector>

#include "boundingbox.hpp"
#include "linemesh.hpp"
#include "trimesh.hpp"
#include "submesh.hpp"
#include "texture.hpp"
#include "trimesh.hpp"
#include "window.hpp"

class PointMass
{
public:
    glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 velocity = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 force = glm::vec3(0.0f, 0.0f, 0.0f);

    float mass = 0.0f;
    float charge = 0.0f;

    BoundingBox boundingbox = BoundingBox();

    std::vector<Submesh> submeshes;

    PointMass() = default;
    PointMass(glm::vec3 position);
    PointMass(glm::vec3 position, float mass);
};

class World
{
private:
    std::vector<PointMass> points;
    void BoundPoint(PointMass &p);

    Shader pointShader = Shader(), boundShader = Shader();
    Texture pointtex = Texture();

    Trimesh pointMesh = Trimesh();
    Linemesh boundMesh = Linemesh();
    std::size_t pointcountscreenshot = 0;

    BoundingBox bounds = BoundingBox();
    float scale = 2.0f;

    Window* window = 0;

    void PopulateDefault();

public:
    void AddPointMass(PointMass &point);

    World() = default;
    ~World();

    bool Initialize(Window &window);
    void Delete();

    void PhysicsUpdate(float deltaTime);
    void Draw();

    // Conversions
    // --------------------------------

    glm::vec2 PixelToScreenSpace(glm::vec2 pixel);
    glm::vec2 ScreenToWorldSpace(glm::vec2 screen);
    glm::vec2 PixelToWorldSpace(glm::vec2 pixel); 
};
