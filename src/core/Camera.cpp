#include "Camera.h"
#include "../utilities/Constants.h"
#include <cmath>

Camera::Camera(const glm::vec3& source, const glm::vec3& destination, const glm::vec3& worldUp,
               float fov, float height, float width)
    : source(source), destination(destination),
      height(height), width(width)
{
    fieldOfView = fov * Constants::PI / 180.0f;
    camDir = glm::normalize(destination - source);
    camRight = glm::normalize(glm::cross(camDir, worldUp));
    camUp = glm::normalize(glm::cross(camRight, camDir));
    halfTanFov = std::tan(fieldOfView / 2.0f);
    aspectRatio = width / height;
}

void Camera::GetRayAtPixel(float x, float y, glm::vec3& rayOrigin, glm::vec3& rayDirection) const {
    float xOffset = ((2.0f * (x + 0.5f) / width) - 1.0f) * aspectRatio * halfTanFov;
    float yOffset = (1.0f - (2.0f * (y + 0.5f) / height)) * halfTanFov;
    rayDirection = glm::normalize(camDir + (xOffset * camRight) + (yOffset * camUp));
    rayOrigin = source;
}
