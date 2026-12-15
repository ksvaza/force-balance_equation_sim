#pragma once

#include <glm/glm.hpp>
#include <unordered_map>
#include <vector>

#include "general.hpp"
#include "mesh.hpp"
#include "texture.hpp"
#include "window.hpp"

#define MAX_DRAWN_POINTS 128 // must match MAX_POINTS in circles.frag

struct PointMass {
    glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 velocity = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 force = glm::vec3(0.0f, 0.0f, 0.0f);

    float mass = 0.0f;
    float charge = 0.0f;

    VertexAccess vaccess = VertexAccess();

    void New(glm::vec3 pos, float mass);
};


class World {
private:
    std::vector<PointMass> points;
    void BoundPoint(PointMass &p);

    Shader worldShader = Shader();
    Texture pointtex = Texture();

    Mesh mesh = Mesh();
    std::size_t pointcountscreenshot = 0;

    BoundingBox bounds;

    void PopulateDefault();

public:
    void AddPointMass(PointMass &point);

    World() = default;
    ~World();

    bool Initialize();
    void Delete();

    void PhysicsUpdate(float deltaTime);
    void Draw(Window &window);
};
