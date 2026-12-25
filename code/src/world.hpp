#pragma once

#include <glm/glm.hpp>
#include <vector>

#include "geometry/boundingbox.hpp"
#include "mesh/linemesh.hpp"
#include "physics/object.hpp"
#include "mesh/trimesh.hpp"
#include "graphics/texture.hpp"
#include "mesh/trimesh.hpp"
#include "platform/window.hpp"
#include "physics/pointmass.hpp"
#include "physics/spring.hpp"

using Target = PointMass*;

class World
{
private:
    std::vector<PointMass> points;
    std::vector<Spring> springs;
    Spring* mouseSpring = 0;
    PointMass* mousePoint = 0;
    void BoundPoint(PointMass &p);

    std::vector<DynamicObject> objects;

    std::vector<Target> mouseTargets; // functionally only the first works
    bool CheckForTargets();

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
