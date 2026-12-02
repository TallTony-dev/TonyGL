#include "Camera.hpp"
#include <glm/ext/matrix_transform.hpp>

Camera::Camera() :
position((0.0f)),
rotation(glm::angleAxis(glm::radians(90.0f), GetUpwardVector()))
{

}

glm::mat4 Camera::GetViewMatrix() {
	return glm::mat4_cast(glm::conjugate(rotation)) * glm::translate(glm::mat4(1.0f), -position);
}

glm::mat4 Camera::GetProjMatrix() {
	return glm::perspective(glm::pi<float>() * 0.25f, 4.0f / 3.0f, 0.1f, 3000.f);
}
glm::vec3 Camera::GetForwardVector() {
	return glm::normalize(rotation * glm::vec3(0.0f, 0.0f, -1.0f));
}
glm::vec3 Camera::GetRightwardsVector() {
	return glm::normalize(rotation * glm::vec3(1.0f, 0.0f, 0.0f));
}
glm::vec3 Camera::GetUpwardVector() {
	return glm::normalize(/*rotation * */glm::vec3(0.0f, 1.0f, 0.0f));
}

void Camera::AdjustPosition(glm::vec3 pos) {
	position += pos;
}

void Camera::AdjustRotation(glm::quat quaternion) {
	rotation = glm::normalize(quaternion * rotation);
}
