#include "Cylinder.h"
#include "../utilities/Constants.h"
#include <cmath>
#include <limits>
#include <algorithm>

Cylinder::Cylinder(const glm::vec3& baseCenter, const glm::vec3& topCenter, float outerRadius, const Material& material, float thickness)
    : SceneObject(material, thickness),
      BaseCenter(baseCenter), TopCenter(topCenter),
      Direction(glm::normalize(topCenter - baseCenter)),
      OuterRadius(outerRadius),
      InnerRadius(outerRadius - thickness),
      Height(glm::length(topCenter - baseCenter)) {}

bool Cylinder::CheckIntersection(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, IntersectionInfo& intersectionInfo) const {
    intersectionInfo = IntersectionInfo{};
    float closestT = std::numeric_limits<float>::infinity();

    IntersectionInfo tempInfo;

    if (CheckIntersectionForCylinder(rayOrigin, rayDirection, OuterRadius, true, tempInfo)
        && tempInfo.TForIntersection < closestT) {
        closestT = tempInfo.TForIntersection;
        intersectionInfo.copy(tempInfo);
    }

    if (Thickness > 0.0f
        && CheckIntersectionForCylinder(rayOrigin, rayDirection, InnerRadius, false, tempInfo)
        && tempInfo.TForIntersection < closestT) {
        closestT = tempInfo.TForIntersection;
        intersectionInfo.copy(tempInfo);
    }

    if (CheckIntersectionForDisk(rayOrigin, rayDirection, OuterRadius, true, tempInfo)
        && tempInfo.TForIntersection < closestT) {
        closestT = tempInfo.TForIntersection;
        intersectionInfo.copy(tempInfo);
    }

    if (CheckIntersectionForDisk(rayOrigin, rayDirection, OuterRadius, false, tempInfo)
        && tempInfo.TForIntersection < closestT) {
        closestT = tempInfo.TForIntersection;
        intersectionInfo.copy(tempInfo);
    }

    return closestT < std::numeric_limits<float>::infinity();
}

bool Cylinder::CheckIntersectionForCylinder(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, float radius, bool isOuter, IntersectionInfo& info) const {
    glm::vec3 D_parallel = glm::dot(rayDirection, Direction) * Direction;
    glm::vec3 D_perpendicular = rayDirection - D_parallel;

    glm::vec3 localRayOrigin = rayOrigin - BaseCenter;
    glm::vec3 localRayOrigin_parallel = glm::dot(localRayOrigin, Direction) * Direction;
    glm::vec3 localRayOrigin_perpendicular = localRayOrigin - localRayOrigin_parallel;

    float a = glm::dot(D_perpendicular, D_perpendicular);

    if (std::abs(a) < Constants::Epsilon)
        return false;

    float b = 2.0f * glm::dot(localRayOrigin_perpendicular, D_perpendicular);
    float c = glm::dot(localRayOrigin_perpendicular, localRayOrigin_perpendicular) - (radius * radius);
    float discriminant = (b * b) - (4 * a * c);

    if (discriminant < 0)
        return false;

    float sqrtDiscriminant = std::sqrt(discriminant);
    float q = b < 0.0f ? (b - sqrtDiscriminant) * -0.5f : (b + sqrtDiscriminant) * -0.5f;

    float t0 = q / a;
    float t1 = c / q;

    if (t0 > t1)
        std::swap(t0, t1);

    for (int i = 0; i < 2; i++) {
        float t = (i == 0) ? t0 : t1;

        if (t <= Constants::Epsilon)
            continue;

        glm::vec3 intersectionPoint = rayOrigin + (t * rayDirection);
        float projection = glm::dot(intersectionPoint - BaseCenter, Direction);

        if (projection < 0.0f || projection > Height)
            continue;

        glm::vec3 toHit = intersectionPoint - BaseCenter;
        glm::vec3 normal = glm::normalize(toHit - (glm::dot(toHit, Direction) * Direction));
        if (!isOuter)
            normal = -normal;

        bool entering = glm::dot(normal, rayDirection) <= 0;
        info = IntersectionInfo{t, intersectionPoint, normal, this->material, this, entering};
        return true;
    }

    return false;
}

bool Cylinder::CheckIntersectionForDisk(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, float radius, bool isTop, IntersectionInfo& info) const {
    float denominator = glm::dot(rayDirection, Direction);

    if (std::abs(denominator) < Constants::Epsilon)
        return false;

    glm::vec3 center = isTop ? TopCenter : BaseCenter;
    float numerator = glm::dot(center - rayOrigin, Direction);
    float t = numerator / denominator;

    if (t <= Constants::Epsilon)
        return false;

    glm::vec3 intersectionPoint = rayOrigin + (t * rayDirection);
    glm::vec3 diff = intersectionPoint - center;
    float distanceSquared = glm::dot(diff, diff);

    if (distanceSquared > radius * radius)
        return false;

    if (Thickness > Constants::Epsilon && distanceSquared < InnerRadius * InnerRadius)
        return false;

    glm::vec3 normal = isTop ? Direction : -Direction;
    bool entering = glm::dot(normal, rayDirection) <= 0;
    info = IntersectionInfo{t, intersectionPoint, normal, this->material, this, entering};
    return true;
}

int Cylinder::CollectAllHits(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, ShadowHit* hits, int maxHits) const {
    int count = 0;
    float transparency = material.Transparency;

    auto collectCylinder = [&](float radius) {
        glm::vec3 D_parallel = glm::dot(rayDirection, Direction) * Direction;
        glm::vec3 D_perpendicular = rayDirection - D_parallel;
        glm::vec3 localRayOrigin = rayOrigin - BaseCenter;
        glm::vec3 localRayOrigin_parallel = glm::dot(localRayOrigin, Direction) * Direction;
        glm::vec3 localRayOrigin_perpendicular = localRayOrigin - localRayOrigin_parallel;

        float a = glm::dot(D_perpendicular, D_perpendicular);
        if (std::abs(a) < Constants::Epsilon) return;

        float b = 2.0f * glm::dot(localRayOrigin_perpendicular, D_perpendicular);
        float c = glm::dot(localRayOrigin_perpendicular, localRayOrigin_perpendicular) - (radius * radius);
        float discriminant = (b * b) - (4 * a * c);
        if (discriminant < 0) return;

        float sqrtD = std::sqrt(discriminant);
        float q = b < 0.0f ? (b - sqrtD) * -0.5f : (b + sqrtD) * -0.5f;
        float t0 = q / a;
        float t1 = c / q;

        for (float t : {t0, t1}) {
            if (t <= Constants::Epsilon || count >= maxHits) continue;
            glm::vec3 ip = rayOrigin + (t * rayDirection);
            float proj = glm::dot(ip - BaseCenter, Direction);
            if (proj >= 0.0f && proj <= Height)
                hits[count++] = {t, transparency};
        }
    };

    auto collectDisk = [&](bool isTop) {
        float denominator = glm::dot(rayDirection, Direction);
        if (std::abs(denominator) < Constants::Epsilon) return;
        glm::vec3 center = isTop ? TopCenter : BaseCenter;
        float t = glm::dot(center - rayOrigin, Direction) / denominator;
        if (t <= Constants::Epsilon || count >= maxHits) return;
        glm::vec3 ip = rayOrigin + (t * rayDirection);
        float distSq = glm::dot(ip - center, ip - center);
        if (distSq > OuterRadius * OuterRadius) return;
        if (Thickness > Constants::Epsilon && distSq < InnerRadius * InnerRadius) return;
        hits[count++] = {t, transparency};
    };

    collectCylinder(OuterRadius);
    if (Thickness > 0.0f)
        collectCylinder(InnerRadius);
    collectDisk(true);
    collectDisk(false);

    return count;
}
