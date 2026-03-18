#include "Plane.h"
#include "../utilities/Constants.h"
#include <cmath>

Plane::Plane(const glm::vec3& center, const glm::vec3& normal, const glm::vec3& u, const glm::vec3& v, const Material& material)
    : SceneObject(material, 0.0f), Center(center), Normal(glm::normalize(normal)), u(u), v(v) {
    // Any point on plane can be written as
    // P = P0 + u * s + v * t
    // where s and t are between -1.0 and 1.0
}

bool Plane::CheckIntersection(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, IntersectionInfo& intersectionInfo) const {
    float denominator = glm::dot(rayDirection, Normal);

    if (std::abs(denominator) < Constants::Epsilon)
        return false;

    float numerator = glm::dot(Center - rayOrigin, Normal);
    float t = numerator / denominator;

    if (t < 0)
        return false;

    glm::vec3 intersectionPoint = rayOrigin + (t * rayDirection);

    // Check if the intersection point is within the bounds of the plane
    glm::vec3 w = intersectionPoint - Center;
    float uDotu = glm::dot(u, u);
    float uDotV = glm::dot(u, v);
    float vDotv = glm::dot(v, v);
    float wDotu = glm::dot(w, u);
    float wDotv = glm::dot(w, v);

    float determinant = (uDotu * vDotv) - (uDotV * uDotV);
    float s_coordinate = ((vDotv * wDotu) - (uDotV * wDotv)) / determinant;
    float t_coordinate = ((uDotu * wDotv) - (uDotV * wDotu)) / determinant;

    if (s_coordinate < -1.0f || s_coordinate > 1.0f || t_coordinate < -1.0f || t_coordinate > 1.0f)
        return false;

    glm::vec3 normal = Normal;
    bool entering = glm::dot(normal, rayDirection) <= 0;
    if (!entering)
        normal = -normal;

    intersectionInfo = IntersectionInfo{t, intersectionPoint, normal, this->material, this, entering};
    return true;
}

int Plane::CollectAllHits(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, ShadowHit* hits, int maxHits) const {
    float denominator = glm::dot(rayDirection, Normal);
    if (std::abs(denominator) < Constants::Epsilon)
        return 0;

    float numerator = glm::dot(Center - rayOrigin, Normal);
    float t = numerator / denominator;
    if (t < 0)
        return 0;

    glm::vec3 intersectionPoint = rayOrigin + (t * rayDirection);
    glm::vec3 w = intersectionPoint - Center;
    float uDotu = glm::dot(u, u);
    float uDotV = glm::dot(u, v);
    float vDotv = glm::dot(v, v);
    float wDotu = glm::dot(w, u);
    float wDotv = glm::dot(w, v);
    float determinant = (uDotu * vDotv) - (uDotV * uDotV);
    float s_coordinate = ((vDotv * wDotu) - (uDotV * wDotv)) / determinant;
    float t_coordinate = ((uDotu * wDotv) - (uDotV * wDotu)) / determinant;

    if (s_coordinate < -1.0f || s_coordinate > 1.0f || t_coordinate < -1.0f || t_coordinate > 1.0f)
        return 0;

    if (maxHits > 0) {
        hits[0] = {t, material.Transparency};
        return 1;
    }
    return 0;
}
