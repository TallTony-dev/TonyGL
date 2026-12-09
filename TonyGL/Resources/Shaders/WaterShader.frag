#version 430 core
in vec3 HeightMod;
in vec2 TexCoord;
in vec3 Pos;

out vec4 FragColor;

uniform sampler2D waterTexture;

layout (std140, binding = 1) uniform OtherInfo {
    float time;
    vec3 sunlight;
} Info;


float rand(vec2 co) {
    return fract(sin(dot(co, vec2(12.9898, 78.233))) * 43758.5453);
}

void main()
{
    vec4 col = vec4(0.67, 0.84, 0.9, 0.5) + vec4(HeightMod, 1) / 4;

    //float rand = 4 * rand(Pos.xy / 4);

    //float blobVal = sin(Pos.x + Info.time) + sin(Pos.z + Info.time) + 0.3 * sin(Info.time / 2.0);
    //if (blobVal < 0.5) {
    //    col += vec4(1,1,1,1);
    //}

    vec3 dx = dFdx(Pos);
    vec3 dy = dFdy(Pos);
    vec3 normal = normalize(cross(dx, dy));
    float light = max(pow(max(dot(normal, -Info.sunlight), 0.0), 2f), 0.0);
    light = min(light + 0.3, 1);
    col.rgb *= light;

    FragColor = texture(waterTexture, TexCoord) * col;
}