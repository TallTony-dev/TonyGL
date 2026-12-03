#include "TerrainMesh.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/noise.hpp>
#include <glad/gl.h>

TerrainMesh::TerrainMesh(int rows, int cols, float spacing)
: spacing(spacing),
	rows(rows),
	cols(cols),
	heightVals(new float[rows * cols]),
	grassTexture("grass.png"),
	snowTexture("snow.jpg"),
	terrainShader("TerrainShader.frag", "VertShader.vert")
{
	terrainShader.UseProgram();
	terrainShader.SetUniform1i("grassTexture", 0);
	terrainShader.SetUniform1i("snowTexture", 1);
	terrainShader.StopUsingProgram();

	float freqMult = 0.2f;
	for (int x = 0; x < rows; x++) {
		for (int y = 0; y < cols; y++) {
			heightVals[x * rows + y] = glm::perlin(glm::vec2(x * spacing * freqMult, y * spacing * freqMult)) 
				+ 20 * glm::perlin(glm::vec2(x * spacing * freqMult * 0.05 + 20000, y * spacing * freqMult * 0.05 + 20000));
		}
	}

	glGenBuffers(1, &vbo);
	glGenBuffers(1, &ebo);
	glGenVertexArrays(1, &vao); // TODO: move VAO out of here maybe?

	RegenerateBuffers();
}

void TerrainMesh::RegenerateBuffers() {
	int vertexLength = 8;
	float *vertices = new float[rows * cols * vertexLength];

	for (int x = 0; x < rows; x++) {
		for (int y = 0; y < cols; y++) {
			int num = x * cols + y;
			vertices[num * vertexLength] = x * spacing;
			vertices[num * vertexLength + 1] = heightVals[num];
			vertices[num * vertexLength + 2] = y * spacing;
			vertices[num * vertexLength + 3] = 1.0f; //r
			vertices[num * vertexLength + 4] = 1.0f;//(x % 15) / 15.0f; //g
			vertices[num * vertexLength + 5] = 1.0f; //b
			vertices[num * vertexLength + 6] = x / 20.0f; //texx
			vertices[num * vertexLength + 7] = y / 20.0f; //texy
		}
	}

	unsigned int *indices = new unsigned int[(rows - 1) * (cols - 1) * 6];

	for (int x = 0; x < rows - 1; x++) {
		for (int y = 0; y < cols - 1; y++) {
			int vertex = x * cols + y;
			int vertexOffset = (x * (cols - 1) + y) * 6;
			indices[vertexOffset] = vertex; //topleft
			indices[vertexOffset + 1] = vertex + 1; //topright
			indices[vertexOffset + 2] = vertex + 1 + cols; //bottomright
			indices[vertexOffset + 3] = vertex; //topleft
			indices[vertexOffset + 4] = vertex + 1 + cols; //bottomright
			indices[vertexOffset + 5] = vertex + cols; //bottomleft
		}
	}

	glBindBuffer(GL_ARRAY_BUFFER, vbo);
	glBufferData(GL_ARRAY_BUFFER, rows * cols * vertexLength * sizeof(float), vertices, GL_STATIC_DRAW);

	glBindVertexArray(vao);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, (rows - 1) * (cols - 1) * 6 * sizeof(unsigned int), indices, GL_STATIC_DRAW);

	//LLM: use proper stride here (forgot to 8 * sizeof(float))
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);

	delete[] vertices;
	delete[] indices;
	//unbind things
	glBindVertexArray(0);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}

TerrainMesh::~TerrainMesh() {
	delete[] heightVals;
	glDeleteBuffers(1, &vbo);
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
