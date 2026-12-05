#pragma once
#include <functional>

#define MeshValue(x, y, cols) (x * cols + y);

class MeshHelper {
public:
	static void GenerateMesh(int rows, int cols, float spacing, unsigned int& vao, unsigned int& ebo, unsigned int& vbo, std::function<float(float, float)> heightTrans);
};
