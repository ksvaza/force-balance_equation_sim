#include <stdio.h>
#include <stdlib.h>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "window.hpp"
#include "shader.hpp"

int main()
{
    Window window;
    if (window.Create(1280, 720, "sim") != 0)
    {
        return 1;
    }
    window.SetIcon("res/textures/logo_ikona.png");

    Shader shader;
    if (shader.Create("res/shaders/lit.vert", "res/shaders/lit.frag") != 0)
    {
        window.Delete();
        return 1;
    }

    const float vertices[] = {
        // x      y      r     g     b
        -0.5f, -0.5f,  1.0f, 0.0f, 0.0f,
         0.5f, -0.5f,  0.0f, 1.0f, 0.0f,
         0.0f,  0.5f,  0.0f, 0.0f, 1.0f,
    };

    unsigned int vao = 0;
    unsigned int vbo = 0;
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    const int stride = 5 * sizeof(float);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, stride, (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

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

        glClearColor(0.1f, 0.1f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        shader.Use();

        // glUniform2f(glGetUniformLocation(program, "uCenter"), );
        // glUniform1f(glGetUniformLocation(program, "uRadius"), 25.0f);
        shader.SetVec3("uCenter", glm::vec3(fbWidth * 0.5f, fbHeight * 0.5f, 0.0f))

        glBindVertexArray(vao);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        window.EndFrame();
    }

    glDeleteBuffers(1, &vbo);
    glDeleteVertexArrays(1, &vao);
    shader.Delete();
    window.Delete();
    glfwTerminate();
    return 0;
}
