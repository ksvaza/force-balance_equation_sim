#pragma once

#include <glm/glm.hpp>
#include <vector>

#include "boundingbox.hpp"
#include "linemesh.hpp"
#include "trimesh.hpp"
#include "texture.hpp"
#include "trimesh.hpp"
#include "window.hpp"
#include "pointmass.hpp"
#include "spring.hpp"

class World
{
private:
    std::vector<PointMass> points;
    std::vector<Spring> springs;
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

    void CheckPointCollision();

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
    glm::vec2 PixelToScreenSpace(glm::vec2 pixel, bool delta);
    glm::vec2 ScreenToWorldSpace(glm::vec2 screen);
    glm::vec2 ScreenToWorldSpace(glm::vec2 screen, bool delta);
    glm::vec2 PixelToWorldSpace(glm::vec2 pixel);
    glm::vec2 PixelToWorldSpace(glm::vec2 pixel, bool delta);
};
