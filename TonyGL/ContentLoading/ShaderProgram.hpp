#pragma once
#include <string>
#include "Shader.hpp"

class ShaderProgram {
public:
	ShaderProgram(std::string fragName, std::string vertName);
	~ShaderProgram();
	const unsigned int GetProgram();
	void UseProgram();
	static void StopUsingProgram();
	void SetUniform1i(std::string uniformName, int val);
private:
	unsigned int program;
};