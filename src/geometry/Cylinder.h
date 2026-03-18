#pragma once

#include "SceneObject.h"

class Cylinder : public SceneObject {
private:
    glm::vec3 BaseCenter;
    glm::vec3 TopCenter;
    glm::vec3 Direction;
    float OuterRadius;
    float InnerRadius;
    float Height;

    bool CheckIntersectionForCylinder(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, float radius, bool isOuter, IntersectionInfo& info) const;
    bool CheckIntersectionForDisk(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, float radius, bool isTop, IntersectionInfo& info) const;

public:
    Cylinder(const glm::vec3& baseCenter, const glm::vec3& topCenter, float outerRadius, const Material& material, float thickness);
    bool CheckIntersection(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, IntersectionInfo& intersectionInfo) const override;
    int CollectAllHits(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, ShadowHit* hits, int maxHits) const override;
};
