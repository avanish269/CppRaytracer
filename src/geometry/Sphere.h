#pragma once

#include "SceneObject.h"

class Sphere : public SceneObject {
private:
    glm::vec3 Center;
    float Radius;

public:
    Sphere(const glm::vec3& center, float radius, const Material& material);
    bool CheckIntersection(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, IntersectionInfo& intersectionInfo) const override;
    int CollectAllHits(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, ShadowHit* hits, int maxHits) const override;
};
