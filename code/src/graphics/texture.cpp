#include "graphics/texture.hpp"
#include <stdio.h>
#include <glad/glad.h>
#include <stb_image.h>

int Texture::Load(const char* path)
{
    int channels = 0;
    // OpenGL expects the first row at the bottom, image files store it at the top
    stbi_set_flip_vertically_on_load(1);
    unsigned char* pixels = stbi_load(path, &width, &height, &channels, 4);
    if (pixels == NULL)
    {
        printf("Failed to load texture %s\n", path);
        return 1;
    }

    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
    glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(pixels);
    return 0;
}

void Texture::Delete()
{
    glDeleteTextures(1, &id);
    id = 0;
}

void Texture::Bind(int unit)
{
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, id);
}
