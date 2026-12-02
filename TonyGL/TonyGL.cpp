#include <iostream>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include "LoadContent.h"
#include "Rendering/TerrainMesh.hpp"
#include "Rendering/Camera.hpp"
#include "ContentLoading/ShaderProgram.hpp"
#include <filesystem>
#include <fstream>
#include <string>
#include <chrono>
#include <thread>
#include <glm/gtc/type_ptr.hpp>

using namespace std;

double mouseX;
double mouseY;
double mouseDeltaX;
double mouseDeltaY;

void HandleInput(GLFWwindow* window, Camera& camera, float deltaTime)
{
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(window, true);

	float cameraSpeed = deltaTime * 100;
	auto cameraFront = glm::normalize(camera.GetForwardVector());

	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
		camera.AdjustPosition(cameraSpeed * cameraFront);
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
		camera.AdjustPosition(-cameraSpeed * cameraFront);
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
		camera.AdjustPosition(-glm::normalize(glm::cross(cameraFront, camera.GetUpwardVector())) * cameraSpeed);
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
		camera.AdjustPosition(glm::normalize(glm::cross(cameraFront, camera.GetUpwardVector())) * cameraSpeed);
	if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
		camera.AdjustPosition(cameraSpeed * camera.GetUpwardVector());
	if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
		camera.AdjustPosition(-cameraSpeed * camera.GetUpwardVector());
	//if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS) {
		camera.AdjustRotation(glm::angleAxis(glm::radians(-(float)mouseDeltaX / 10.0f), camera.GetUpwardVector()));
		camera.AdjustRotation(glm::angleAxis(glm::radians(-(float)mouseDeltaY / 10.0f), camera.GetRightwardsVector()));
	//}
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
		window = glfwCreateWindow(960, 540, "I wanna relearn opengl", NULL, NULL);
		if (!window) {
			throw std::runtime_error("Window creation failed");
		}

		glfwMakeContextCurrent(window);

		if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress)) {
			throw std::runtime_error("GLAD init failed");
		}

		//hide mouse
		glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

		//glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); //wireframe mode

		glEnable(GL_DEPTH_TEST);

		glDepthFunc(GL_LESS);

		Camera camera{};
		camera.AdjustPosition(glm::vec3(0, 100, 0));
		camera.AdjustRotation(glm::angleAxis(glm::radians(180.0f), camera.GetUpwardVector()));

		ShaderProgram shader("FragShader.frag", "VertShader.vert");
		shader.UseProgram();
		int viewProjLoc = glGetUniformLocation(shader.GetProgram(), "viewProj");
		int modelLoc = glGetUniformLocation(shader.GetProgram(), "model");

		TerrainMesh mesh(800, 800, 2.0f);

		float prevTime = glfwGetTime();
		while (!glfwWindowShouldClose(window))
		{
			float deltaTime = glfwGetTime() - prevTime;
			prevTime = glfwGetTime();

			double prevMouseX = mouseX;
			double prevMouseY = mouseY;
			glfwGetCursorPos(window, &mouseX, &mouseY);
			mouseDeltaX = mouseX - prevMouseX;
			mouseDeltaY = mouseY - prevMouseY;

			HandleInput(window, camera, deltaTime);

			glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
			glClearColor(0.2f, 0.3f, 0.3f, 1.0f);

			glUniformMatrix4fv(viewProjLoc, 1, GL_FALSE, glm::value_ptr(camera.GetProjMatrix() * camera.GetViewMatrix()));

			//ex setting model mat
			glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(glm::translate(glm::mat4(1.0f), -glm::vec3(0, 0, 0))));

			mesh.Draw();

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
