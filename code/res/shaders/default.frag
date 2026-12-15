#version 330 core

in vec3 normal;
in vec2 texCoord;

out vec4 fragColour;

void main()
{
    fragColour = vec4(0.8f, 0.2f, 0.1f, 1.0);
}
