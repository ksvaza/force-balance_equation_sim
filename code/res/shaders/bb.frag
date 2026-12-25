#version 330 core

in vec3 normal;
uniform vec3 colour;

out vec4 fragColour;

void main()
{
    fragColour = vec4(colour.rgb, 1.0f); // vec4(0.0f, 1.0f, 0.0f, 1.0f);
}
