#include "platform/window.hpp"
#include <stdio.h>
#include <stb_image.h>

int Window::Create(int width, int height, const char* title)
{
    if (!glfwInit())
    {
        printf("Failed to initialise GLFW\n");
        return 1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    handle = glfwCreateWindow(width, height, title, NULL, NULL);
    if (handle == NULL)
    {
        printf("Failed to create window\n");
        glfwTerminate();
        return 2;
    }
    glfwMakeContextCurrent(handle);
    glfwSwapInterval(1);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        printf("Failed to initialise GLAD\n");
        Delete();
        return 3;
    }

    UpdateSize();
    return 0;
}

void Window::Delete()
{
    glfwDestroyWindow(handle);
    handle = NULL;
    glfwTerminate();
}

int Window::SetIcon(const char* path)
{
    GLFWimage icon;
    int channels = 0;
    stbi_set_flip_vertically_on_load(0);
    icon.pixels = stbi_load(path, &icon.width, &icon.height, &channels, 4);
    if (icon.pixels == NULL)
    {
        printf("Failed to load icon %s\n", path);
        return 1;
    }
    glfwSetWindowIcon(handle, 1, &icon);
    stbi_image_free(icon.pixels);
    return 0;
}

bool Window::ShouldClose()
{
    return glfwWindowShouldClose(handle);
}

void Window::Close()
{
    glfwSetWindowShouldClose(handle, GLFW_TRUE);
}

void Window::UpdateSize()
{
    int w, h;

    glfwGetFramebufferSize(handle, &w, &h);

    if ((width != w) || (height != h)) aspectChanged = true;
    width = w;
    height = h;

    glViewport(0, 0, width, height);
}

float Window::AspectRatio()
{
    if (height == 0)
    {
        return 1.0f;
    }
    return (float)width / (float)height;
}

bool Window::AspectChanged()
{
    return aspectChanged;
}

void Window::EndFrame()
{
    aspectChanged = false;
    glfwSwapBuffers(handle);
    glfwPollEvents();
}
