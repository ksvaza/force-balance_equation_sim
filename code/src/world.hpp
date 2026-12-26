#pragma once

#include <glm/glm.hpp>
#include <vector>

#include "geometry/boundingbox.hpp"
#include "graphics/camera.hpp"
#include "mesh/linemesh.hpp"
#include "physics/object.hpp"
#include "graphics/texture.hpp"
#include "platform/window.hpp"

class World
{
private:
    std::vector<DynamicObject> objects;

    Shader pointShader = Shader(), boundShader = Shader();
    Texture pointtex = Texture();

    Linemesh boundMesh = Linemesh();

    BoundingBox bounds = BoundingBox();
    float scale = 2.0f;

    Window* window = 0;
    Camera camera = Camera();

    void PopulateDefault();

public:
    World() = default;
    ~World() = default;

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
