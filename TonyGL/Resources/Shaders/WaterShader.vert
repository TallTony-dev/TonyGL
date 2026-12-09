#version 430 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec3 aColor;
layout (location = 3) in vec2 aTexCoord;

out vec3 HeightMod;
out vec2 TexCoord;
out vec3 Pos;

layout (std140, binding = 0) uniform CameraBlock {
    mat4 viewProj;
} CameraData;

layout (std140, binding = 1) uniform OtherInfo {
    float time;
    vec3 sunlight;
} Info;

//uniform mat4 model;

float rand(vec2 co) {
    return fract(sin(dot(co, vec2(12.9898, 78.233))) * 43758.5453);
}

void main()
{
    float heightMod = sin(aPos.x / 4.0 + aPos.z / 7.0 + aPos.z / 2.0 + aPos.x / 3.0 + Info.time) + cos(aPos.x / 10.0 - aPos.z / 14.0 - Info.time);
    
    // adapted from https://thebookofshaders.com/11
    vec2 i = floor(aPos.xz + heightMod / 4);
    float f = fract(aPos.x + aPos.z + heightMod / 4);
    float random = mix(rand(i), rand(i + 1.0), smoothstep(0.,1.,f));

    heightMod += random * 3;

    vec3 pos = aPos + vec3(0,heightMod,0);
    gl_Position = CameraData.viewProj * vec4(pos, 1.0);
    HeightMod = vec3(heightMod);
    TexCoord = aTexCoord;
    Pos = pos;
}