#pragma once
#include "IDrawable.hpp"
#include "../ContentLoading/Texture2D.hpp"
#include "../ContentLoading/ShaderProgram.hpp"

constexpr float spacing = 8.0f;

class Water : public IDrawable {
public:
	Water(int width, int length);
	~Water();
	void Draw() override;
	void RegenerateBuffers();
private:
	unsigned int vbo;
	unsigned int ebo;
	unsigned int vao; //should probably not be in this class but fine
	int meshWidth;
	int meshHeight;
	Texture2D waterTexture;
	ShaderProgram waterShader;
};