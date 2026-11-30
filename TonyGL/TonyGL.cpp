#include "TonyGL.h"
#include "LoadContent.h"
#include "Rendering/Camera.hpp"
#include "ContentLoading/ShaderProgram.hpp"
#include <filesystem>
#include <fstream>
#include <string>
#include <chrono>
#include <thread>
#include <glm/gtc/type_ptr.hpp>

using namespace std;

// https://learnopengl.com/Getting-started/Hello-Triangle
float vertices[] = {
	 0.5f,  0.5f, -1.0f,  // top right
	 0.5f, -0.5f, -1.0f,  // bottom right
	-0.5f, -0.5f, -1.0f,  // bottom left
	-0.5f,  0.5f, -1.0f   // top left 
};
unsigned int indices[] = {  // note that we start from 0!
	0, 1, 3,   // first triangle
	1, 2, 3    // second triangle
};

void HandleInput(GLFWwindow* window, Camera& camera, float deltaTime)
{
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(window, true);

	float cameraSpeed = deltaTime;
	auto cameraFront = glm::normalize(camera.GetForwardVector());

	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
		camera.AdjustPosition(cameraSpeed * cameraFront);
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
		camera.AdjustPosition(-cameraSpeed * cameraFront);
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
		camera.AdjustPosition(-glm::normalize(glm::cross(cameraFront, camera.GetUpwardVector())) * cameraSpeed);
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
		camera.AdjustPosition(glm::normalize(glm::cross(cameraFront, camera.GetUpwardVector())) * cameraSpeed);
}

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


		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); //wireframe mode

		Camera camera{};

		ShaderProgram shader("FragShader.frag", "VertShader.vert");
		shader.UseProgram();


		unsigned int VBO;
		glGenBuffers(1, &VBO);

		unsigned int VAO;
		glGenVertexArrays(1, &VAO);
		
		unsigned int EBO;
		glGenBuffers(1, &EBO);

		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);


		glBindVertexArray(VAO);

		glBindBuffer(GL_ARRAY_BUFFER, VBO);
		glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
		glEnableVertexAttribArray(0);

		glBindVertexArray(VAO);


		int viewProjLoc = glGetUniformLocation(shader.GetProgram(), "viewProj");
		int modelLoc = glGetUniformLocation(shader.GetProgram(), "model");

		float prevTime = glfwGetTime();
		while (!glfwWindowShouldClose(window))
		{
			float deltaTime = glfwGetTime() - prevTime;
			prevTime = glfwGetTime();

			HandleInput(window, camera, deltaTime);

			glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
			glClear(GL_COLOR_BUFFER_BIT);
			glUniformMatrix4fv(viewProjLoc, 1, GL_FALSE, glm::value_ptr(camera.GetProjMatrix() * camera.GetViewMatrix()));


			// draw our first triangle
			glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(glm::translate(glm::mat4(1.0f), -glm::vec3(0, 0, 0))));

			glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
			glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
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
