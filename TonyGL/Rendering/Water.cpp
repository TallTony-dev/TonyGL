#include "Water.hpp"
#include "MeshHelper.hpp"

Water::Water(int width, int height):
	waterTexture("water.jpg"),
	waterShader("WaterShader.frag", "WaterShader.vert"),
	meshWidth(width),
	meshHeight(height)
{
	glGenBuffers(1, &vbo);
	glGenBuffers(1, &ebo);
	glGenVertexArrays(1, &vao); // TODO: move VAO out of here maybe?
	RegenerateBuffers();
}

Water::~Water() {
	glDeleteBuffers(1, &vbo);
	glDeleteBuffers(1, &ebo);
	glDeleteVertexArrays(1, &vao);
}

void Water::RegenerateBuffers() {
	MeshHelper::GenerateMesh(meshHeight, meshWidth, spacing, vao, ebo, vbo, ([](float x, float y) -> float{return 0;}
	));
}

void Water::Draw() {
	waterShader.UseProgram();
	glBindVertexArray(vao);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);

	waterTexture.SetActive(GL_TEXTURE0);
	glDrawElements(GL_TRIANGLES, (meshHeight - 1) * (meshWidth - 1) * 6, GL_UNSIGNED_INT, 0);
	Texture2D::UnsetTexture(GL_TEXTURE0);

	glBindVertexArray(0);
	ShaderProgram::StopUsingProgram();
}