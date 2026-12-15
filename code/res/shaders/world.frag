#version 330 core

in vec3 normal;
in vec2 texCoord;

uniform sampler2D diffuseTexture;

out vec4 fragColour;

void main()
{
    vec3 baseColour = texture(diffuseTexture, texCoord).rgb;
    fragColour = vec4(baseColour, 1.0);
    //fragColour = vec4(0.8f, 0.2f, 0.1f, 1.0);
}
