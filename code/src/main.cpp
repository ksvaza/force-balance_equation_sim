#include <stdio.h>
#include <stdlib.h>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "platform/inputs.hpp"
#include "platform/window.hpp"
#include "world.hpp"

int main()
{
    printf("Sveika, pasaule!\n");

    Window window;
    if (window.Create(1280, 720, "sim") != 0)
    {
        return 1;
    }
    window.SetIcon("res/textures/logo_ikona.png");

    Inputs::Initialize(window);

    World world = World();
    if (!world.Initialize(window))
    {
        window.Delete();
        return 1;
    }

    double lastTime = glfwGetTime();
    while (!window.ShouldClose())
    {
        double time = glfwGetTime();
        float deltaTime = (float)(time - lastTime);
        if (deltaTime > 0.1f) deltaTime = 0.1f;
        lastTime = time;

        if (glfwGetKey(window.handle, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        {
            window.Close();
        }

        window.UpdateSize();
        for (int i = 0; i < 1; i++) world.PhysicsUpdate(deltaTime / 1.0f);

        glClearColor(245.0f / 255.0f, 245.0f / 255.0f, 245.0f / 255.0f, 255.0f / 255.0f); // skyblue
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        world.Draw();

        Inputs::Update();

        window.EndFrame();
    }

    world.Delete();
    window.Delete();
    glfwTerminate();
    return 0;
}
