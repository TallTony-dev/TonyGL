#version 430 core

#define BLENDTHRESH 4
#define SNOWHEIGHT 30

in vec3 Color;
in vec2 TexCoord;
in vec3 Pos;
in vec3 Normal;

out vec4 FragColor;

uniform sampler2D grassTexture;
uniform sampler2D snowTexture;

layout (std140, binding = 1) uniform OtherInfo {
    float time;
    vec3 sunlight;
} Info;

void main()
{
    vec4 col;
    if (Pos.y > BLENDTHRESH + SNOWHEIGHT) {
        col = texture(snowTexture, TexCoord) * vec4(Color, 1.0);
    }
    else if (Pos.y >= -BLENDTHRESH + SNOWHEIGHT) {
        float mixVal = (Pos.y + BLENDTHRESH - SNOWHEIGHT) / (2 * BLENDTHRESH);
        col = mix(texture(grassTexture, TexCoord), texture(snowTexture, TexCoord), mixVal) * vec4(Color, 1.0);
    }
    else {
        col = texture(grassTexture, TexCoord) * vec4(Color, 1.0);
    }

    float light = max(dot(normalize(Normal), -Info.sunlight), 0.0);
    light = min(light + 0.3, 1);
    col.rgb *= light;
    FragColor = col;
}