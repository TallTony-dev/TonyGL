#include "Camera.hpp"
#include <glm/ext/matrix_transform.hpp>

glm::mat4 Camera::GetViewMatrix() {
	return glm::translate(glm::mat4(1.0f), -position) * glm::mat4_cast(rotation);
}

glm::mat4 Camera::GetProjMatrix() {
	return glm::perspective(glm::pi<float>() * 0.25f, 4.0f / 3.0f, 0.1f, 100.f);
}
glm::vec3 Camera::GetForwardVector() {
	return rotation * glm::vec3(0.0f, 0.0f, -1.0f);
}
glm::vec3 Camera::GetUpwardVector() {
	return rotation * glm::vec3(0.0f, 1.0f, 0.0f);
}

void Camera::AdjustPosition(glm::vec3 pos) {
	position += pos;
}

void Camera::AdjustRotation(glm::quat quaternion) {
	rotation *= quaternion;
}
