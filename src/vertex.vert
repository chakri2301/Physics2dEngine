#version 330 core
layout(location = 0) in vec2 aPos;
layout(location = 1) in vec3 inColor;
out vec3 color;
out vec2 FragPos;

uniform mat3 transform;
uniform vec2 center;

void main()
{
    gl_Position = vec4(transform*vec3(aPos, 1.0f), 1.0);
    color = inColor;
    FragPos = aPos;
}
