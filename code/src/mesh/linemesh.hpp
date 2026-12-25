#pragma once

#include "mesh/mesh.hpp"

#include <array>

using Line = std::array<unsigned int, 2>;

class Linemesh : public Mesh
{
private:
    std::vector<Line> lines;
    bool lineSizeChanged = true;

public:
    Linemesh() = default;
    Linemesh(std::size_t vertexCount, std::size_t lineCount);
    ~Linemesh() override = default;

    void Delete() override;

    void Rebuild() override;
    void Update() override;
    void Draw() override;
    void Print() override;

    std::size_t GetLineCount() const;
    const std::vector<Line>& GetLines() const;
    bool LineExists(const Line &line) const;

    void AppendLine(const Line &line);
    bool AppendLines(const std::vector<Line> lines);
    bool AppendMesh(Linemesh &mesh);

    // MeshGenerator
    // ----------------

    static Linemesh Quad(float size);
    static Linemesh Quad(float size, glm::vec3 pos);

    static Linemesh Rectangle(glm::vec2 size);
    static Linemesh Rectangle(glm::vec2 size, glm::vec3 pos);

    static Linemesh Segment(glm::vec3 a, glm::vec3 b);

    // not implemented
        static Linemesh Quad(float size, glm::vec3 pos, glm::vec3 normal);
    // --------
};
