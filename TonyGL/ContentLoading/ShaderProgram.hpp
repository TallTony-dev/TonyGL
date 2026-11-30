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
private:
	unsigned int program;
};