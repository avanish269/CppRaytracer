#pragma once

#include <glm/glm.hpp>

class Camera {
private:
    glm::vec3 source;
    glm::vec3 destination;
    glm::vec3 camUp;
    glm::vec3 camRight;
    glm::vec3 camDir;
    float height;
    float width;
    float fieldOfView;
    float halfTanFov;
    float aspectRatio;

public:
    Camera(const glm::vec3& source, const glm::vec3& destination, const glm::vec3& worldUp,
           float fov, float height, float width);

    void GetRayAtPixel(float x, float y, glm::vec3& rayOrigin, glm::vec3& rayDirection) const;
};
