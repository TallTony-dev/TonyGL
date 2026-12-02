#pragma once
#include <string>
#include <glad/gl.h>

class Texture2D {
public:
	Texture2D(std::string fileName);
	~Texture2D();
	void SetActive(unsigned int textureUnit = GL_TEXTURE0);
	static void UnsetTexture(unsigned int textureUnit = GL_TEXTURE0);
private:
	unsigned int texture;
	int width;
	int height;
};