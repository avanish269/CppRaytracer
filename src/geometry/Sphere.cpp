#include "Sphere.h"
#include <cmath>

Sphere::Sphere(const glm::vec3& center, float radius, const Material& material)
    : SceneObject(material, 0.0f), Center(center), Radius(radius) {}

bool Sphere::CheckIntersection(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, IntersectionInfo& intersectionInfo) const {
    glm::vec3 oc = rayOrigin - Center;
    float a = glm::dot(rayDirection, rayDirection);
    float b = 2.0f * glm::dot(oc, rayDirection);
    float c = glm::dot(oc, oc) - (Radius * Radius);
    float discriminant = (b * b) - (4 * a * c);

    if (discriminant < 0)
        return false;

    float sqrtDiscriminant = std::sqrt(discriminant);
    float q = b < 0.0f ? (b - sqrtDiscriminant) * -0.5f : (b + sqrtDiscriminant) * -0.5f;

    float t0 = q / a;
    float t1 = c / q;

    if (t0 > t1)
        std::swap(t0, t1);

    float t = t0;
    if (t0 < 0) {
        t = t1;
        if (t1 < 0)
            return false;
    }

    glm::vec3 intersectionPoint = rayOrigin + (t * rayDirection);
    glm::vec3 normal = glm::normalize(intersectionPoint - Center);

    bool entering = glm::dot(normal, rayDirection) <= 0;
    if (!entering)
        normal = -normal;

    intersectionInfo = IntersectionInfo{t, intersectionPoint, normal, this->material, this, entering};
    return true;
}

int Sphere::CollectAllHits(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, ShadowHit* hits, int maxHits) const {
    glm::vec3 oc = rayOrigin - Center;
    float a = glm::dot(rayDirection, rayDirection);
    float b = 2.0f * glm::dot(oc, rayDirection);
    float c = glm::dot(oc, oc) - (Radius * Radius);
    float discriminant = (b * b) - (4 * a * c);

    if (discriminant < 0)
        return 0;

    float sqrtDiscriminant = std::sqrt(discriminant);
    float q = b < 0.0f ? (b - sqrtDiscriminant) * -0.5f : (b + sqrtDiscriminant) * -0.5f;

    float t0 = q / a;
    float t1 = c / q;
    float transparency = material.Transparency;
    int count = 0;

    if (t0 > 0 && count < maxHits)
        hits[count++] = {t0, transparency};
    if (t1 > 0 && t1 != t0 && count < maxHits)
        hits[count++] = {t1, transparency};

    return count;
}
