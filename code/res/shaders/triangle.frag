#version 330 core

in vec3 colour;
out vec4 fragColour;

uniform vec2 uCenter;   // framebuffer pixels, origin bottom-left
uniform float uRadius;

void main()
{
    fragColour = vec4(colour, 1.0);

    if (distance(gl_FragCoord.xy, uCenter) < uRadius)
        fragColour = vec4(1.0);
}
