#pragma once

#include "IntersectionInfo.h"
#include "../geometry/SceneObject.h"
#include "../lighting/Light.h"
#include "../lighting/AreaLight.h"
#include <vector>
#include <memory>
#include <glm/glm.hpp>

class Scene {
private:
    glm::vec3 ambientColor;
    std::vector<std::unique_ptr<SceneObject>> sceneObjects;
    std::vector<std::unique_ptr<Light>> lights;
    std::vector<std::unique_ptr<AreaLight>> areaLights;

    void CreateScene();

public:
    Scene();

    bool areaLightEnabled = true;
    void SetAreaLightPosition(const glm::vec3& center);

    bool CheckIntersection(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, IntersectionInfo& intersectionInfo) const;
    bool CheckIntersection(const glm::vec3& rayOrigin, const glm::vec3& rayDirection) const;
    bool CheckIntersection(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, float maxDistance) const;
    float ComputeShadowTransmittance(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, float maxDistance) const;
    glm::vec3 RayCast(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, int depth) const;
};
