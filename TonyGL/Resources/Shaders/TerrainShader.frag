#version 430 core

#define BLENDTRESH 4
#define SNOWHEIGHT 1.5

in vec3 Color;
in vec2 TexCoord;
in vec3 Pos;

out vec4 FragColor;

uniform sampler2D grassTexture;
uniform sampler2D snowTexture;

void main()
{
    if (Pos.y > BLENDTRESH + SNOWHEIGHT) {
        FragColor = texture(snowTexture, TexCoord) * vec4(Color, 1.0);
    }
    else if (Pos.y > -BLENDTRESH + SNOWHEIGHT) {
        float mixVal = (Pos.y + BLENDTRESH - SNOWHEIGHT) / (2 * BLENDTRESH);
        FragColor = mix(texture(grassTexture, TexCoord), texture(snowTexture, TexCoord), mixVal) * vec4(Color, 1.0);
    }
    else {
        FragColor = texture(grassTexture, TexCoord) * vec4(Color, 1.0);
    }
}