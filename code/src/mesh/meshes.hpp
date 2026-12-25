#pragma once

#include "mesh/trimesh.hpp"
#include "mesh/linemesh.hpp"

class Meshes
{
public:
    static Linemesh TrimeshToLinemesh(const Trimesh &mesh);
};
