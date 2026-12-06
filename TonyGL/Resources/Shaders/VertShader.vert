#version 430 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec3 aColor;
layout (location = 3) in vec2 aTexCoord;

out vec3 Color;
out vec2 TexCoord;
out vec3 Pos;
out vec3 Normal;

layout (std140, binding = 0) uniform CameraBlock {
    mat4 viewProj;
} CameraData;

layout (std140, binding = 1) uniform OtherInfo {
    float time;
    vec3 sunlight;
} Info;

//uniform mat4 model;

void main()
{
    gl_Position = CameraData.viewProj * vec4(aPos, 1.0); //model * vec4(aPos, 1.0);
    Color = aColor;
    TexCoord = aTexCoord;
    Pos = aPos;
    Normal = aNormal;
}