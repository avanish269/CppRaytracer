#pragma once

#include "SceneObject.h"

class Hemisphere : public SceneObject {
private:
    glm::vec3 Center;
    glm::vec3 Normal;
    float OuterRadius;
    float InnerRadius;

    bool CheckIntersectionForSphere(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, float r, bool isOuter, IntersectionInfo& info) const;
    bool CheckIntersectionWithPlane(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, IntersectionInfo& intersectionInfo) const;

public:
    Hemisphere(const glm::vec3& center, const glm::vec3& normal, float outerRadius, const Material& material, float thickness);
    bool CheckIntersection(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, IntersectionInfo& intersectionInfo) const override;
    int CollectAllHits(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, ShadowHit* hits, int maxHits) const override;
};
