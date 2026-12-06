#version 430 core
in vec3 Color;
in vec2 TexCoord;
in vec3 Pos;
in vec3 Normal;

out vec4 FragColor;

uniform sampler2D ourTexture;

//depth things from learnopengl
//float near = 0.1; 
//float far  = 100.0; 
  
//float LinearizeDepth(float depth) 
//{
//    float z = depth * 2.0 - 1.0; // back to NDC 
//    return (2.0 * near * far) / (far + near - z * (far - near));	
//}

void main()
{
    //float depth = LinearizeDepth(gl_FragCoord.z) / far;

    FragColor = texture(ourTexture, TexCoord) * vec4(Color, 1.0);
}