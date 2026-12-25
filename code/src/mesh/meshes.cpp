#include "mesh/meshes.hpp"
#include "mesh/linemesh.hpp"

Linemesh Meshes::TrimeshToLinemesh(const Trimesh &mesh)
{
    Linemesh m = Linemesh();

    const std::vector<Vertex> &vs = mesh.GetVertices();
    m.AppendVertices(vs);

    for (const Triangle &t : mesh.GetTriangles())
    {
        Line ls[3] =
        {
            {t[0], t[1]},
            {t[1], t[2]},
            {t[2], t[0]}
        };

        for (Line &l : ls) if (!m.LineExists(l)) m.AppendLine(l);
    }

    return m;
}
