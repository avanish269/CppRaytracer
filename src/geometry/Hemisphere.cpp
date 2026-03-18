#include "Hemisphere.h"
#include "../utilities/Constants.h"
#include <cmath>
#include <limits>

Hemisphere::Hemisphere(const glm::vec3& center, const glm::vec3& normal, float outerRadius, const Material& material, float thickness)
    : SceneObject(material, thickness),
      Center(center), Normal(glm::normalize(normal)),
      OuterRadius(outerRadius), InnerRadius(outerRadius - thickness) {}

bool Hemisphere::CheckIntersection(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, IntersectionInfo& intersectionInfo) const {
    intersectionInfo = IntersectionInfo{};
    float closestIntersection = std::numeric_limits<float>::infinity();

    IntersectionInfo tempInfo;

    // Check intersection with the outer sphere
    if (CheckIntersectionForSphere(rayOrigin, rayDirection, OuterRadius, true, tempInfo)
        && tempInfo.TForIntersection < closestIntersection) {
        closestIntersection = tempInfo.TForIntersection;
        intersectionInfo.copy(tempInfo);
    }

    // Check intersection with the inner sphere (if hollow)
    if (Thickness > 0.0f) {
        if (CheckIntersectionForSphere(rayOrigin, rayDirection, InnerRadius, false, tempInfo)
            && tempInfo.TForIntersection < closestIntersection) {
            closestIntersection = tempInfo.TForIntersection;
            intersectionInfo.copy(tempInfo);
        }
    }

    // Check intersection with the flat circular base
    if (CheckIntersectionWithPlane(rayOrigin, rayDirection, tempInfo)
        && tempInfo.TForIntersection < closestIntersection) {
        closestIntersection = tempInfo.TForIntersection;
        intersectionInfo.copy(tempInfo);
    }

    return closestIntersection < std::numeric_limits<float>::infinity();
}

bool Hemisphere::CheckIntersectionForSphere(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, float r, bool isOuter, IntersectionInfo& info) const {
    glm::vec3 oc = rayOrigin - Center;
    float a = glm::dot(rayDirection, rayDirection);
    float b = 2.0f * glm::dot(oc, rayDirection);
    float c = glm::dot(oc, oc) - (r * r);
    float discriminant = (b * b) - (4 * a * c);

    if (discriminant < 0)
        return false;

    float sqrtDiscriminant = std::sqrt(discriminant);
    float q = b < 0.0f ? (b - sqrtDiscriminant) * -0.5f : (b + sqrtDiscriminant) * -0.5f;

    float t0 = q / a;
    float t1 = c / q;

    if (t0 > t1)
        std::swap(t0, t1);

    float candidates[2] = {t0, t1};
    for (float t : candidates) {
        if (t <= 0.0f)
            continue;

        glm::vec3 intersectionPoint = rayOrigin + (t * rayDirection);
        glm::vec3 ic = intersectionPoint - Center;

        if (glm::dot(ic, Normal) >= 0.0f) {
            glm::vec3 normal = glm::normalize(intersectionPoint - Center);
            if (!isOuter)
                normal = -normal;

            bool entering = glm::dot(normal, rayDirection) <= 0;
            info = IntersectionInfo{t, intersectionPoint, normal, this->material, this, entering};
            return true;
        }
    }

    return false;
}

// Ray-plane intersection logic for the flat circular face (the open side of the hemisphere)
bool Hemisphere::CheckIntersectionWithPlane(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, IntersectionInfo& intersectionInfo) const {
    // We assume the plane equation is (P - Center) · Normal = 0
    float denominator = glm::dot(rayDirection, Normal);

    if (std::abs(denominator) < Constants::Epsilon)
        return false;

    float numerator = glm::dot(Center - rayOrigin, Normal);
    float t = numerator / denominator;

    if (t < 0)
        return false;

    glm::vec3 intersectionPoint = rayOrigin + (t * rayDirection);

    // Check if the intersection point is within the bounds of the flat circle (hemisphere opening)
    float distFromCenter = glm::distance(intersectionPoint, Center);

    if (distFromCenter > OuterRadius || (distFromCenter < InnerRadius && Thickness > Constants::Epsilon))
        return false;

    glm::vec3 normal = Normal;
    bool entering = glm::dot(normal, rayDirection) <= 0;
    if (!entering)
        normal = -normal;

    intersectionInfo = IntersectionInfo{t, intersectionPoint, normal, this->material, this, entering};
    return true;
}

int Hemisphere::CollectAllHits(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, ShadowHit* hits, int maxHits) const {
    int count = 0;
    float transparency = material.Transparency;

    auto collectSphere = [&](float r) {
        glm::vec3 oc = rayOrigin - Center;
        float a = glm::dot(rayDirection, rayDirection);
        float b = 2.0f * glm::dot(oc, rayDirection);
        float c = glm::dot(oc, oc) - (r * r);
        float discriminant = (b * b) - (4 * a * c);
        if (discriminant < 0) return;

        float sqrtD = std::sqrt(discriminant);
        float q = b < 0.0f ? (b - sqrtD) * -0.5f : (b + sqrtD) * -0.5f;
        float t0 = q / a;
        float t1 = c / q;

        for (float t : {t0, t1}) {
            if (t <= 0.0f || count >= maxHits) continue;
            glm::vec3 ip = rayOrigin + (t * rayDirection);
            if (glm::dot(ip - Center, Normal) >= 0.0f)
                hits[count++] = {t, transparency};
        }
    };

    collectSphere(OuterRadius);
    if (Thickness > 0.0f)
        collectSphere(InnerRadius);

    // Flat base
    float denominator = glm::dot(rayDirection, Normal);
    if (std::abs(denominator) > Constants::Epsilon) {
        float t = glm::dot(Center - rayOrigin, Normal) / denominator;
        if (t > 0 && count < maxHits) {
            glm::vec3 ip = rayOrigin + (t * rayDirection);
            float distSq = glm::dot(ip - Center, ip - Center);
            bool inBounds = distSq <= OuterRadius * OuterRadius;
            if (Thickness > Constants::Epsilon)
                inBounds = inBounds && distSq >= InnerRadius * InnerRadius;
            if (inBounds)
                hits[count++] = {t, transparency};
        }
    }

    return count;
}
