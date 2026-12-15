#include <stdio.h>
#include <stdlib.h>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "window.hpp"
#include "shader.hpp"
#include "world.hpp"

int main()
{
    Window window;
    if (window.Create(1280, 720, "sim") != 0)
    {
        return 1;
    }
    window.SetIcon("res/textures/logo_ikona.png");

    Shader shader;
    if (shader.Create("res/shaders/default.vert", "res/shaders/default.frag") != 0)
    {
        window.Delete();
        return 1;
    }

    World world = World();
    world.Initialize();

    double lastTime = glfwGetTime();
    while (!window.ShouldClose())
    {
        double time = glfwGetTime();
        float deltaTime = (float)(time - lastTime);
        lastTime = time;

        if (glfwGetKey(window.handle, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        {
            window.Close();
        }

        window.UpdateSize();

        world.PhysicsUpdate(deltaTime);

        shader.Use();
        world.Draw(window);

        window.EndFrame();
    }

    world.Delete();
    shader.Delete();
    window.Delete();
    glfwTerminate();
    return 0;
}
