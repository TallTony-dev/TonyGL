#include "MeshHelper.hpp"
#include <functional>
#include <glad/gl.h>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>

void MeshHelper::GenerateMesh(int rows, int cols, float spacing, unsigned int& vao, unsigned int& ebo, unsigned int& vbo, std::function<float(float, float)> heightTrans) {	
	int vertexLength = 11;
	float* vertices = new float[rows * cols * vertexLength];

	for (int x = 0; x < rows; x++) {
		for (int y = 0; y < cols; y++) {
			int num = x * cols + y;
			vertices[num * vertexLength] = x * spacing;
			vertices[num * vertexLength + 1] = heightTrans(x * spacing, y * spacing);
			vertices[num * vertexLength + 2] = y * spacing;

			vertices[num * vertexLength + 3] = 0; //normal x
			vertices[num * vertexLength + 4] = 0; //normal y
			vertices[num * vertexLength + 5] = 0; //normal z

			vertices[num * vertexLength + 6] = 1.0f; //r
			vertices[num * vertexLength + 7] = 1.0f;//(x % 15) / 15.0f; //g
			vertices[num * vertexLength + 8] = 1.0f; //b
			vertices[num * vertexLength + 9] = x / 20.0f; //texx
			vertices[num * vertexLength + 10] = y / 20.0f; //texy
		}
	}

	unsigned int* indices = new unsigned int[(rows - 1) * (cols - 1) * 6];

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

			//LLM: helpers to get positon and to add normal vals
			auto position = [&](unsigned int index) {
				const int base = index * vertexLength;
				return glm::vec3(vertices[base], vertices[base + 1], vertices[base + 2]);
				};

			auto addNormal = [&](unsigned int index, const glm::vec3& normal) {
				const int base = index * vertexLength + 3;
				vertices[base] += normal.x;
				vertices[base + 1] += normal.y;
				vertices[base + 2] += normal.z;
				};

			glm::vec3 tl = position(indices[vertexOffset]);
			glm::vec3 tr = position(indices[vertexOffset + 1]);
			glm::vec3 br = position(indices[vertexOffset + 2]);
			glm::vec3 bl = position(indices[vertexOffset + 5]);

			glm::vec3 normUR = glm::cross(tr - tl, br - tl);
			glm::vec3 normLL = glm::cross(br - tl, bl - tl);

			addNormal(indices[vertexOffset], normUR + normLL);
			addNormal(indices[vertexOffset + 1], normUR);
			addNormal(indices[vertexOffset + 2], normUR + normLL);
			addNormal(indices[vertexOffset + 5], normLL);
		}
	}

	//normalize normals
	for (int x = 1; x < rows - 1; x++) {
		for (int y = 1; y < cols - 1; y++) {
			int num = x * cols + y;
			glm::vec3 normSum(vertices[num * vertexLength + 3],vertices[num * vertexLength + 4], vertices[num * vertexLength + 5]);
			normSum = glm::normalize(normSum);
			vertices[num * vertexLength + 3] = normSum.x; //normal x
			vertices[num * vertexLength + 4] = normSum.y; //normal y
			vertices[num * vertexLength + 5] = normSum.z; //normal z
		}
	}

	glBindBuffer(GL_ARRAY_BUFFER, vbo);
	glBufferData(GL_ARRAY_BUFFER, rows * cols * vertexLength * sizeof(float), vertices, GL_STATIC_DRAW);

	glBindVertexArray(vao);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, (rows - 1) * (cols - 1) * 6 * sizeof(unsigned int), indices, GL_STATIC_DRAW);

	//LLM: use proper stride here (forgot to 8 * sizeof(float))
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);
	glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(9 * sizeof(float)));
	glEnableVertexAttribArray(3);

	delete[] vertices;
	delete[] indices;
	//unbind things
	glBindVertexArray(0);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}