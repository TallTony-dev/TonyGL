#include <glm/vec3.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/mat4x4.hpp>
#pragma once

class Camera {
public:
	Camera();
	glm::mat4 GetViewMatrix();
	glm::mat4 GetProjMatrix();
	glm::vec3 GetForwardVector();
	glm::vec3 GetRightwardsVector();
	glm::vec3 GetUpwardVector();
	void AdjustPosition(glm::vec3 pos);
	void AdjustRotation(glm::quat quaternion);
private:
	glm::vec3 position;
	glm::quat rotation;
};