#pragma once

#include "trimesh.hpp"
#include "linemesh.hpp"

class Meshes
{
public:
    static Linemesh TrimeshToLinemesh(const Trimesh &mesh);
};
