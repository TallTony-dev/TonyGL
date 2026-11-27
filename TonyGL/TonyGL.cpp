#include "TonyGL.h"
#include "LoadContent.h"
#include "ContentLoading/ShaderProgram.hpp"
#include <filesystem>
#include <fstream>
#include <string>
#include <chrono>
#include <thread>

using namespace std;

float vertices[] = {
	-0.5f, -0.5f, 0.0f,
	 0.5f, -0.5f, 0.0f,
	 0.0f,  0.5f, 0.0f
};

int main()
{
	if (!glfwInit()) {
		throw std::runtime_error("GLFW init failed");
	}

	GLFWwindow* window;
	try 
	{
		// core 4.3 cause i wanna try compute shaders kinda
		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
		window = glfwCreateWindow(640, 480, "I wanna relearn opengl", NULL, NULL);
		if (!window) {
			throw std::runtime_error("Window creation failed");
		}

		glfwMakeContextCurrent(window);

		if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress)) {
			throw std::runtime_error("GLAD init failed");
		}

		
		ShaderProgram shader("FragShader.frag", "VertShader.vert");
		shader.UseProgram();

		unsigned int VBO;
		glGenBuffers(1, &VBO);

		unsigned int VAO;
		glGenVertexArrays(1, &VAO);

		// 1. bind Vertex Array Object
		glBindVertexArray(VAO);
		// 2. copy our vertices array in a buffer for OpenGL to use
		glBindBuffer(GL_ARRAY_BUFFER, VBO);
		glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
		// 3. then set our vertex attributes pointers
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
		glEnableVertexAttribArray(0);

		glBindVertexArray(VAO);

		while (!glfwWindowShouldClose(window))
		{
			if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
				glfwSetWindowShouldClose(window, true);

			glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
			glClear(GL_COLOR_BUFFER_BIT);


			// draw our first triangle
			glBindVertexArray(VAO); // seeing as we only have a single VAO there's no need to bind it every time, but we'll do so to keep things a bit more organized
			glDrawArrays(GL_TRIANGLES, 0, 3);
			// glBindVertexArray(0); // no need to unbind it every time 


			glfwSwapBuffers(window);
			glfwPollEvents();
		}


		cout << "Hello CMake." << endl;



	}
	catch (const std::exception& e)
	{
		if (window) {
			glfwDestroyWindow(window);
		}

		glfwTerminate();
		cerr << "Error: " << e.what() << endl;
		return -1;
	}
	return 0;
}
