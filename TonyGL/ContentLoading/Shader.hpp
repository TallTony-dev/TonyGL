#pragma once
#include <string>

class Shader {
public:
	Shader(std::string shaderFileName, unsigned int shaderType);
	~Shader();

	const unsigned int GetShader();
private:
	unsigned int shader;
};