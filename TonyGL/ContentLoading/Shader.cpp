#include "LoadContent.h"
#include "Shader.hpp"
#include <glad/gl.h>

Shader::Shader(std::string fileName, unsigned int shaderType) {
	shader = LoadShader(fileName, shaderType);
}

Shader::~Shader() {
	glDeleteShader(shader);
}

const unsigned int Shader::GetShader() {
	return shader;
}