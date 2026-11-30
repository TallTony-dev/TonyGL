#version 430 core
layout (location = 0) in vec3 aPos;

uniform mat4 viewProj;
uniform mat4 model;

void main()
{
    gl_Position = viewProj * model * vec4(aPos.x, aPos.y, aPos.z, 1.0);
}