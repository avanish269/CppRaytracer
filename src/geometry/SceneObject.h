#pragma once

#include "../core/Material.h"
#include "../core/IntersectionInfo.h"
#include <glm/glm.hpp>

struct ShadowHit {
    float t;
    float transparency;
};

class SceneObject {
public:
    Material material;
    const float Thickness;

    virtual ~SceneObject() = default;

    virtual bool CheckIntersection(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, IntersectionInfo& intersectionInfo) const = 0;

    virtual int CollectAllHits(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, ShadowHit* hits, int maxHits) const = 0;

protected:
    SceneObject(const Material& material, float thickness)
        : material(material), Thickness(thickness) {}
};
