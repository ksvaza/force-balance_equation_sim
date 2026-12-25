#include "graphics/shader.hpp"
#include <stdio.h>
#include <stdlib.h>
#include <glad/glad.h>
#include <glm/gtc/type_ptr.hpp>

static char* ReadFile(const char* path)
{
    FILE* file = fopen(path, "rb");
    if (file == NULL)
    {
        printf("Failed to open %s\n", path);
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    long length = ftell(file);
    fseek(file, 0, SEEK_SET);

    char* text = (char*)malloc(length + 1);
    fread(text, 1, length, file);
    text[length] = '\0';
    fclose(file);
    return text;
}

static unsigned int CompileShader(const char* path, GLenum type)
{
    char* source = ReadFile(path);
    if (source == NULL)
    {
        return 0;
    }

    unsigned int shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, NULL);
    glCompileShader(shader);
    free(source);

    int success = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        char log[1024];
        glGetShaderInfoLog(shader, sizeof(log), NULL, log);
        printf("%s:\n%s\n", path, log);
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}

int Shader::Create(const char* vertexPath, const char* fragmentPath)
{
    unsigned int vertexShader = CompileShader(vertexPath, GL_VERTEX_SHADER);
    unsigned int fragmentShader = CompileShader(fragmentPath, GL_FRAGMENT_SHADER);
    if (vertexShader == 0 || fragmentShader == 0)
    {
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        return 1;
    }

    program = glCreateProgram();
    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program);
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    int success = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success)
    {
        char log[1024];
        glGetProgramInfoLog(program, sizeof(log), NULL, log);
        printf("%s + %s:\n%s\n", vertexPath, fragmentPath, log);
        Delete();
        return 2;
    }
    return 0;
}

void Shader::Delete()
{
    glDeleteProgram(program);
    program = 0;
}

void Shader::Use()
{
    glUseProgram(program);
}

void Shader::SetInt(const char* name, int value)
{
    glUniform1i(glGetUniformLocation(program, name), value);
}

void Shader::SetFloat(const char* name, float value)
{
    glUniform1f(glGetUniformLocation(program, name), value);
}

void Shader::SetVec2(const char* name, glm::vec2 value)
{
    glUniform2fv(glGetUniformLocation(program, name), 1, glm::value_ptr(value));
}

void Shader::SetVec2Array(const char* name, int count, const glm::vec2* values)
{
    glUniform2fv(glGetUniformLocation(program, name), count, glm::value_ptr(*values));
}

void Shader::SetVec3(const char* name, glm::vec3 value)
{
    glUniform3fv(glGetUniformLocation(program, name), 1, glm::value_ptr(value));
}

void Shader::SetMat3(const char* name, glm::mat3 value)
{
    glUniformMatrix3fv(glGetUniformLocation(program, name), 1, GL_FALSE, glm::value_ptr(value));
}

void Shader::SetMat4(const char* name, glm::mat4 value)
{
    glUniformMatrix4fv(glGetUniformLocation(program, name), 1, GL_FALSE, glm::value_ptr(value));
}
