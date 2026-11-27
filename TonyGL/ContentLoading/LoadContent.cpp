#include "LoadContent.h"
#include <fstream>
#include <iostream>
#include <string>
#include <glad/gl.h>

unsigned int LoadShader(std::string shaderFileName, unsigned int shaderType) {
	std::ifstream file("Resources\\Shaders\\" + shaderFileName);
	std::string contents((std::istreambuf_iterator<char>(file)),
		std::istreambuf_iterator<char>());
	const char* data = contents.c_str();

	unsigned int shader;
	shader = glCreateShader(shaderType);
	glShaderSource(shader, 1, &data, NULL);
	glCompileShader(shader);

	int  success;
	char infoLog[512];
	glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		glGetShaderInfoLog(shader, 512, NULL, infoLog);
		std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
	}

	return shader;
}