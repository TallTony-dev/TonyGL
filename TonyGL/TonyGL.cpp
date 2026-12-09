#include <iostream>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include "LoadContent.h"
#include "Rendering/TerrainMesh.hpp"
#include "Rendering/Camera.hpp"
#include "ContentLoading/ShaderProgram.hpp"
#include "Rendering/Water.hpp"
#include <filesystem>
#include <fstream>
#include <string>
#include <chrono>
#include <thread>
#include <glm/gtc/type_ptr.hpp>
#include <cstddef>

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

//TEMP
//LLM: align struct properly for std140 layout
struct alignas(16) OtherShaderData {
	float time;
	float padding[3];
	glm::vec4 sunlight;
};
static_assert(offsetof(OtherShaderData, sunlight) == 16);
static_assert(sizeof(OtherShaderData) == 32);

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
		window = glfwCreateWindow(1440, 810, "I wanna relearn opengl", NULL, NULL);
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

		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		Camera camera{};
		camera.AdjustPosition(glm::vec3(0, 100, 0));
		camera.AdjustRotation(glm::angleAxis(glm::radians(180.0f), camera.GetUpwardVector()));

		//ShaderProgram shader("FragShader.frag", "VertShader.vert");
		//shader.UseProgram();

		//kinda llm by proxy of google: use a ubo to share viewproj across shader programs 
		unsigned int cameraDataUbo;
		glGenBuffers(1, &cameraDataUbo);
		glBindBuffer(GL_UNIFORM_BUFFER, cameraDataUbo);
		glBufferData(GL_UNIFORM_BUFFER, sizeof(glm::mat4), nullptr, GL_DYNAMIC_DRAW);

		unsigned int otherDataUbo;
		glGenBuffers(1, &otherDataUbo);
		glBindBuffer(GL_UNIFORM_BUFFER, otherDataUbo);
		glBufferData(GL_UNIFORM_BUFFER, sizeof(OtherShaderData), nullptr, GL_DYNAMIC_DRAW);

		glBindBuffer(GL_UNIFORM_BUFFER, 0);

		glBindBufferBase(GL_UNIFORM_BUFFER, 0, cameraDataUbo);
		glBindBufferBase(GL_UNIFORM_BUFFER, 1, otherDataUbo);

		//int modelLoc = glGetUniformLocation(shader.GetProgram(), "model");
		//glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(glm::translate(glm::mat4(1.0f), -glm::vec3(0, 0, 0))));

		TerrainMesh mesh(400, 400, 4.0f);
		Water water(200, 200);

		float prevTime = glfwGetTime();
		while (!glfwWindowShouldClose(window))
		{
			// update stuff
			float deltaTime = glfwGetTime() - prevTime;
			prevTime = glfwGetTime();

			double prevMouseX = mouseX;
			double prevMouseY = mouseY;
			glfwGetCursorPos(window, &mouseX, &mouseY);
			mouseDeltaX = mouseX - prevMouseX;
			mouseDeltaY = mouseY - prevMouseY;

			HandleInput(window, camera, deltaTime);

			glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
			glClearColor(0.2f, 0.3f, 0.5f, 1.0f);

			OtherShaderData data{};
			data.time = prevTime;
			glm::vec3 sunlight = glm::normalize(glm::vec3(0, sin(prevTime / 4), cos(prevTime / 4)));
			data.sunlight = glm::vec4(sunlight, 0.0f);

			glBindBuffer(GL_UNIFORM_BUFFER, cameraDataUbo);
			glBufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(glm::mat4), glm::value_ptr(camera.GetProjMatrix() * camera.GetViewMatrix()));
			glBindBuffer(GL_UNIFORM_BUFFER, otherDataUbo);
			glBufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(OtherShaderData), &data);
			glBindBuffer(GL_UNIFORM_BUFFER, 0);

			// draw stuff

			mesh.Draw();
			water.Draw();

			glfwSwapBuffers(window);
			glfwPollEvents();
		}

		glDeleteBuffers(1, &cameraDataUbo);
		glDeleteBuffers(1, &otherDataUbo);
		cout << "Hello CMake." << endl; //hi lol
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
	glfwDestroyWindow(window);
	glfwTerminate();
	return 0;
}
