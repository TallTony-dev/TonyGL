#include "TerrainMesh.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/noise.hpp>
#include <glad/gl.h>

TerrainMesh::TerrainMesh(int rows, int cols, float spacing) {
	this->spacing = spacing;
	this->rows = rows;
	this->cols = cols;
	heightVals = new float[rows * cols];

	float freqMult = 0.2f;
	for (int x = 0; x < rows; x++) {
		for (int y = 0; y < cols; y++) {
			heightVals[x * rows + y] = glm::perlin(glm::vec2(x * spacing * freqMult, y * spacing * freqMult)) 
				+ glm::perlin(glm::vec2(x * spacing * freqMult * 2 + 10000, y * spacing * freqMult * 2 + 10000))
				+ 20 * glm::perlin(glm::vec2(x * spacing * freqMult * 0.05 + 20000, y * spacing * freqMult * 0.005 + 20000));
		}
	}

	glGenBuffers(1, &vbo);
	glGenBuffers(1, &ebo);
	glGenVertexArrays(1, &vao); // TODO: move VAO out of here probably

	RegenerateBuffers();
}

void TerrainMesh::RegenerateBuffers() {
	int vertexLength = 3;
	float *vertices = new float[rows * cols * vertexLength];

	for (int x = 0; x < rows; x++) {
		for (int y = 0; y < cols; y++) {
			int num = x * cols + y;
			vertices[num * 3] = x * spacing;
			vertices[num * 3 + 1] = heightVals[x * rows + y];
			vertices[num * 3 + 2] = y * spacing;
		}
	}

	int *indices = new int[rows * cols * 2 * 3];

	for (int x = 0; x < rows - 1; x++) {
		for (int y = 0; y < cols - 1; y++) {
			int num = x * cols + y;
			indices[num * 6] = num; //topleft
			indices[num * 6 + 1] = num + 1; //topright
			indices[num * 6 + 2] = num + 1 + cols; //bottomright
			indices[num * 6 + 3] = num; //topleft
			indices[num * 6 + 4] = num + 1 + cols; //bottomright
			indices[num * 6 + 5] = num + cols; //bottomleft
		}
	}

	glBindBuffer(GL_ARRAY_BUFFER, vbo);
	glBufferData(GL_ARRAY_BUFFER, rows * cols * vertexLength * sizeof(float), vertices, GL_STATIC_DRAW);

	glBindVertexArray(vao);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, rows * cols * 2 * 3 * sizeof(unsigned int), indices, GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, vertexLength * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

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
	int vertexLength = 3;
	glBindVertexArray(vao);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);

	glDrawElements(GL_TRIANGLES, rows * cols * 2 * vertexLength, GL_UNSIGNED_INT, 0);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
}
