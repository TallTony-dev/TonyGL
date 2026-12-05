#include "TerrainMesh.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/noise.hpp>
#include <glad/gl.h>
#include "MeshHelper.hpp"

TerrainMesh::TerrainMesh(int rows, int cols, float spacing)
: spacing(spacing),
	rows(rows),
	cols(cols),
	grassTexture("grass.png"),
	snowTexture("snow.jpg"),
	terrainShader("TerrainShader.frag", "VertShader.vert")
{
	terrainShader.UseProgram();
	terrainShader.SetUniform1i("grassTexture", 0);
	terrainShader.SetUniform1i("snowTexture", 1);
	terrainShader.StopUsingProgram();

	glGenBuffers(1, &vbo);
	glGenBuffers(1, &ebo);
	glGenVertexArrays(1, &vao); // TODO: move VAO out of here maybe?

	RegenerateBuffers();
}

void TerrainMesh::RegenerateBuffers() {
	MeshHelper::GenerateMesh(rows, cols, spacing, vao, ebo, vbo, ([](float x, float y) -> float
	{
		return glm::perlin(2.0f * glm::vec2(x * perlinFreqMult, y * perlinFreqMult))
			+ 100 * glm::perlin(glm::vec2(x * perlinFreqMult * 0.05 + 20000, y * perlinFreqMult * 0.05 + 20000));
	}
	));
}

TerrainMesh::~TerrainMesh() {
	glDeleteBuffers(1, &vbo);
	glDeleteBuffers(1, &ebo);
	glDeleteVertexArrays(1, &vao);
}

void TerrainMesh::Draw() {
	terrainShader.UseProgram();
	glBindVertexArray(vao);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);

	grassTexture.SetActive(GL_TEXTURE0);
	snowTexture.SetActive(GL_TEXTURE1);
	glDrawElements(GL_TRIANGLES, (rows - 1) * (cols - 1) * 6, GL_UNSIGNED_INT, 0);
	Texture2D::UnsetTexture(GL_TEXTURE0);
	Texture2D::UnsetTexture(GL_TEXTURE1);

	glBindVertexArray(0);
	ShaderProgram::StopUsingProgram();
}
