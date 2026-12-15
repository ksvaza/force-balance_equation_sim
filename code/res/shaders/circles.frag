#version 330 core

#define MAX_POINTS 128

uniform vec2 uResolution;
uniform float uViewHalfHeight;
uniform vec2 uPoints[MAX_POINTS];
uniform int uPointCount;
uniform float uRadius;

out vec4 fragColour;

void main()
{
    vec2 world = (gl_FragCoord.xy - uResolution * 0.5) / uResolution.y * 2.0 * uViewHalfHeight;

    fragColour = vec4(0.1, 0.1, 0.12, 1.0);

    for (int i = 0; i < uPointCount; i++)
    {
        if (distance(world, uPoints[i]) < uRadius)
        {
            fragColour = vec4(0.027, 0.988, 0.341, 1.0);
            break;
        }
    }
}
