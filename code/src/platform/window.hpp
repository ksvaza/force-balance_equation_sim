#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>

struct Window
{
    GLFWwindow* handle = NULL;
    int width = 0;
    int height = 0;

    bool aspectChanged = true;

    int Create(int width, int height, const char* title);
    void Delete();
    int SetIcon(const char* path);
    bool ShouldClose();
    void Close();
    void UpdateSize();
    float AspectRatio();
    bool AspectChanged();
    void EndFrame();
};
