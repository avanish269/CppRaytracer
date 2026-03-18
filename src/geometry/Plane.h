#pragma once

#include "SceneObject.h"

class Plane : public SceneObject {
private:
    glm::vec3 Center;
    glm::vec3 Normal;
    glm::vec3 u; // Vector u (span of the plane)
    glm::vec3 v; // Vector v (span of the plane)

public:
    Plane(const glm::vec3& center, const glm::vec3& normal, const glm::vec3& u, const glm::vec3& v, const Material& material);
    bool CheckIntersection(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, IntersectionInfo& intersectionInfo) const override;
    int CollectAllHits(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, ShadowHit* hits, int maxHits) const override;
};
