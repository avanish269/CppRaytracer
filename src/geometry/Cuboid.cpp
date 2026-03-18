#include "Cuboid.h"
#include "../utilities/Constants.h"
#include <cmath>
#include <algorithm>
#include <limits>

Cuboid::Cuboid(
    const glm::vec3& corner1, const glm::vec3& corner2,
    const glm::vec3& corner3, const glm::vec3& corner4,
    const glm::vec3& corner5, const glm::vec3& corner6,
    const glm::vec3& corner7, const glm::vec3& corner8,
    float width, float height, float depth,
    const Material& material)
    : SceneObject(material, 0.0f),
      Corners{corner1, corner2, corner3, corner4, corner5, corner6, corner7, corner8},
      Width(width), Height(height), Depth(depth)
{
    Center = (corner1 + corner2 + corner3 + corner4 + corner5 + corner6 + corner7 + corner8) / 8.0f;

    BuildEdges();
    BuildRotationMatrix();

    worldToLocal = glm::transpose(localToWorld);

    boxMin = glm::vec3(-Width / 2.0f, -Height / 2.0f, -Depth / 2.0f);
    boxMax = glm::vec3(Width / 2.0f, Height / 2.0f, Depth / 2.0f);
}

inline bool Cuboid::ApproximatelyEquals(float a, float b) {
    return std::abs(a - b) < Constants::Offset1e3f;
}

void Cuboid::BuildEdges() {
    float widthSquared = Width * Width;
    float heightSquared = Height * Height;
    float depthSquared = Depth * Depth;

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (i == j)
                continue;

            glm::vec3 diff = Corners[i] - Corners[j];
            float distanceSquared = glm::dot(diff, diff);

            if (ApproximatelyEquals(distanceSquared, widthSquared)
                || ApproximatelyEquals(distanceSquared, heightSquared)
                || ApproximatelyEquals(distanceSquared, depthSquared))
            {
                Adjacency[i].insert(j);
                Adjacency[j].insert(i);
            }
        }
    }
}

void Cuboid::BuildRotationMatrix() {
    glm::vec3 p0 = Corners[0];
    auto& adj = Adjacency[0];
    auto it = adj.begin();
    int idx1 = *it++;
    int idx2 = *it;
    glm::vec3 p1 = Corners[idx1];
    glm::vec3 p2 = Corners[idx2];

    Right = glm::normalize(p1 - p0);
    Up = glm::normalize(p2 - p0);
    Forward = glm::normalize(glm::cross(Right, Up));

    // Columns are Right, Up, Forward
    localToWorld = glm::mat3(Right, Up, Forward);
}

bool Cuboid::CheckIntersection(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, IntersectionInfo& intersectionInfo) const {
    glm::vec3 localOrigin = worldToLocal * (rayOrigin - Center);
    glm::vec3 localDirection = worldToLocal * rayDirection;

    float tMin = -std::numeric_limits<float>::infinity();
    float tMax = std::numeric_limits<float>::infinity();

    // Axis - X
    {
        float invD = 1.0f / localDirection.x;
        float t1 = (boxMin.x - localOrigin.x) * invD;
        float t2 = (boxMax.x - localOrigin.x) * invD;
        if (invD < 0.0f) std::swap(t1, t2);
        tMin = std::max(tMin, t1);
        tMax = std::min(tMax, t2);
        if (tMin > tMax) return false;
    }

    // Axis - Y
    {
        float invD = 1.0f / localDirection.y;
        float t1 = (boxMin.y - localOrigin.y) * invD;
        float t2 = (boxMax.y - localOrigin.y) * invD;
        if (invD < 0.0f) std::swap(t1, t2);
        tMin = std::max(tMin, t1);
        tMax = std::min(tMax, t2);
        if (tMin > tMax) return false;
    }

    // Axis - Z
    {
        float invD = 1.0f / localDirection.z;
        float t1 = (boxMin.z - localOrigin.z) * invD;
        float t2 = (boxMax.z - localOrigin.z) * invD;
        if (invD < 0.0f) std::swap(t1, t2);
        tMin = std::max(tMin, t1);
        tMax = std::min(tMax, t2);
        if (tMin > tMax) return false;
    }

    if (tMax < 0)
        return false;

    float t = tMin >= 0 ? tMin : tMax;

    glm::vec3 localIntersectionPoint = localOrigin + t * localDirection;

    glm::vec3 localNormal;
    if (std::abs(localIntersectionPoint.x - boxMin.x) < Constants::Offset1e4f)
        localNormal = glm::vec3(-1, 0, 0);
    else if (std::abs(localIntersectionPoint.x - boxMax.x) < Constants::Offset1e4f)
        localNormal = glm::vec3(1, 0, 0);
    else if (std::abs(localIntersectionPoint.y - boxMin.y) < Constants::Offset1e4f)
        localNormal = glm::vec3(0, -1, 0);
    else if (std::abs(localIntersectionPoint.y - boxMax.y) < Constants::Offset1e4f)
        localNormal = glm::vec3(0, 1, 0);
    else if (std::abs(localIntersectionPoint.z - boxMin.z) < Constants::Offset1e4f)
        localNormal = glm::vec3(0, 0, -1);
    else
        localNormal = glm::vec3(0, 0, 1);

    glm::vec3 worldIntersectionPoint = localToWorld * localIntersectionPoint + Center;
    glm::vec3 normal = glm::normalize(localToWorld * localNormal);

    bool entering = glm::dot(normal, rayDirection) <= 0;
    if (!entering)
        normal = -normal;

    intersectionInfo = IntersectionInfo{t, worldIntersectionPoint, normal, this->material, this, entering};
    return true;
}

int Cuboid::CollectAllHits(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, ShadowHit* hits, int maxHits) const {
    glm::vec3 localOrigin = worldToLocal * (rayOrigin - Center);
    glm::vec3 localDirection = worldToLocal * rayDirection;

    float tMin = -std::numeric_limits<float>::infinity();
    float tMax = std::numeric_limits<float>::infinity();

    for (int axis = 0; axis < 3; axis++) {
        float invD = 1.0f / localDirection[axis];
        float t1 = (boxMin[axis] - localOrigin[axis]) * invD;
        float t2 = (boxMax[axis] - localOrigin[axis]) * invD;
        if (invD < 0.0f) std::swap(t1, t2);
        tMin = std::max(tMin, t1);
        tMax = std::min(tMax, t2);
        if (tMin > tMax) return 0;
    }

    if (tMax < 0)
        return 0;

    float transparency = material.Transparency;
    int count = 0;

    if (tMin > 0 && count < maxHits)
        hits[count++] = {tMin, transparency};
    if (tMax > 0 && tMax != tMin && count < maxHits)
        hits[count++] = {tMax, transparency};

    return count;
}
