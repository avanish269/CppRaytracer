#pragma once

#include "SceneObject.h"
#include <glm/glm.hpp>
#include <array>
#include <unordered_map>
#include <unordered_set>

class Cuboid : public SceneObject {
private:
    std::array<glm::vec3, 8> Corners;
    glm::vec3 Center;
    float Width;
    float Height;
    float Depth;

    glm::vec3 Right;
    glm::vec3 Up;
    glm::vec3 Forward;

    // localToWorld columns = [Right, Up, Forward]
    glm::mat3 localToWorld;
    glm::mat3 worldToLocal;

    glm::vec3 boxMin;
    glm::vec3 boxMax;

    std::unordered_map<int, std::unordered_set<int>> Adjacency;

    void BuildEdges();
    void BuildRotationMatrix();
    static inline bool ApproximatelyEquals(float a, float b);

public:
    Cuboid(
        const glm::vec3& corner1, const glm::vec3& corner2,
        const glm::vec3& corner3, const glm::vec3& corner4,
        const glm::vec3& corner5, const glm::vec3& corner6,
        const glm::vec3& corner7, const glm::vec3& corner8,
        float width, float height, float depth,
        const Material& material);

    bool CheckIntersection(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, IntersectionInfo& intersectionInfo) const override;
    int CollectAllHits(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, ShadowHit* hits, int maxHits) const override;
};
