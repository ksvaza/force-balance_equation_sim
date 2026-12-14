#pragma once

#include <glm/glm.hpp>
#include <vector>

struct PointMass {
    glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 velocity = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 force = glm::vec3(0.0f, 0.0f, 0.0f);

    float mass = 0.0f;
    float charge = 0.0f;

    void New(glm::vec3 pos, float mass);
};

struct BoundingBox {
    glm::vec3 boundingBoxB = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 boundingBoxT = glm::vec3(0.0f, 0.0f, 0.0f);

    void Create(glm::vec3 centre, glm::vec3 size);
};


class World {
private:
    std::vector<PointMass> points;
    void BoundPoint(PointMass &p);

    BoundingBox bounds;
public:
    void AddPointMass(PointMass &point);

    void Create();
    void InitDefault();
    void PhysicsUpdate(float deltaTime);
    void Draw();
};
