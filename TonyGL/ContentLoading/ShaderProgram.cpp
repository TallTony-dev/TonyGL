#include "ShaderProgram.hpp"
#include "Shader.hpp"
#include <glad/gl.h>
#include <iostream>

ShaderProgram::ShaderProgram(std::string fragName, std::string vertName) {
	program = glCreateProgram();
	glAttachShader(program, Shader(fragName, GL_FRAGMENT_SHADER).GetShader());
	glAttachShader(program, Shader(vertName, GL_VERTEX_SHADER).GetShader());
	glLinkProgram(program);


	int  success;
	char infoLog[512];
	glGetShaderiv(program, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		glGetShaderInfoLog(program, 512, NULL, infoLog);
		std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
	}
}

ShaderProgram::~ShaderProgram() {
	glDeleteProgram(program);
}

void ShaderProgram::UseProgram() {
	glUseProgram(program);
}

void ShaderProgram::StopUsingProgram() {
	glUseProgram(0);
}