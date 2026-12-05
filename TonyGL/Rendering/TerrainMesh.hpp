#pragma once
#include "IDrawable.hpp"
#include "../ContentLoading/Texture2D.hpp"
#include "../ContentLoading/ShaderProgram.hpp"

constexpr float perlinFreqMult = 0.2f;

class TerrainMesh : public IDrawable {
public:
	TerrainMesh(int rows, int cols, float spacing);
	~TerrainMesh();
	void Draw() override;
	void RegenerateBuffers();
private:
	float spacing;
	int rows;
	int cols;
	unsigned int vbo;
	unsigned int ebo;
	unsigned int vao; //should probably not be in this class but fine
	Texture2D grassTexture;
	Texture2D snowTexture;
	ShaderProgram terrainShader;
};