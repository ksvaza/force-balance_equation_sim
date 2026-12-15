#pragma once

struct Texture
{
    unsigned int id = 0;
    int width = 0;
    int height = 0;

    int Load(const char* path);
    void Delete();
    void Bind(int unit);
};
