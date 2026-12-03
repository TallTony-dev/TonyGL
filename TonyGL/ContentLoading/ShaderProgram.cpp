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
	glGetProgramiv(program, GL_LINK_STATUS, &success);
	if (!success)
	{
		glGetProgramInfoLog(program, 512, NULL, infoLog);
		std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
	}
}

ShaderProgram::~ShaderProgram() {
	glDeleteProgram(program);
}

const unsigned int ShaderProgram::GetProgram() {
	return program;
}

void ShaderProgram::UseProgram() {
	glUseProgram(program);
}

void ShaderProgram::StopUsingProgram() {
	glUseProgram(0);
}

void ShaderProgram::SetUniform1i(std::string uniformName, int val) {
	glUniform1i(glGetUniformLocation(program, uniformName.c_str()), val);
}