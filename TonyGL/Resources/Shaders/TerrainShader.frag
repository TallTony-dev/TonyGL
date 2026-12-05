#version 430 core

#define BLENDTHRESH 4
#define SNOWHEIGHT 30

in vec3 Color;
in vec2 TexCoord;
in vec3 Pos;

out vec4 FragColor;

uniform sampler2D grassTexture;
uniform sampler2D snowTexture;

void main()
{
    if (Pos.y > BLENDTHRESH + SNOWHEIGHT) {
        FragColor = texture(snowTexture, TexCoord) * vec4(Color, 1.0);
    }
    else if (Pos.y >= -BLENDTHRESH + SNOWHEIGHT) {
        float mixVal = (Pos.y + BLENDTHRESH - SNOWHEIGHT) / (2 * BLENDTHRESH);
        FragColor = mix(texture(grassTexture, TexCoord), texture(snowTexture, TexCoord), mixVal) * vec4(Color, 1.0);
    }
    else {
        FragColor = texture(grassTexture, TexCoord) * vec4(Color, 1.0);
    }
}