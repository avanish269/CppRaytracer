#pragma once

#include "AreaLight.h"

class RectangleAreaLight : public AreaLight {
private:
    glm::vec3 corner1; // One corner of the rectangle
    glm::vec3 corner2; // Diagonal corner of the rectangle
    glm::vec3 corner3; // Third corner (used for the normal)
    glm::vec3 edge1;
    glm::vec3 edge2;

    inline float Quantize(float value, int levels) const {
        float step = 1.0f / levels;
        return std::floor(value / step) * step;
    }

public:
    RectangleAreaLight(const glm::vec3& corner1, const glm::vec3& corner2, const glm::vec3& corner3,
                       float constantAttenuation, float linearAttenuation, float quadraticAttenuation,
                       float intensity, const glm::vec3& color);

    glm::vec3 SampleRandomPoint() const override;

    glm::vec3 GetShadowRayDirection(const glm::vec3& pointFrom, const glm::vec3& sampledPointOnLightSurface) const override;

    void SetCenter(const glm::vec3& center);

    std::pair<glm::vec3, glm::vec3> GetDiffuseAndSpecularColorBlinnPhong(
        const glm::vec3& rayOrigin, const glm::vec3& rayDirection,
        const IntersectionInfo& intersectionInfo, const glm::vec3& sampledPointOnLightSurface) const override;

    std::pair<glm::vec3, glm::vec3> GetDiffuseAndSpecularColorCelShading(
        const glm::vec3& rayOrigin, const glm::vec3& rayDirection,
        const IntersectionInfo& intersectionInfo, const glm::vec3& sampledPointOnLightSurface) const override;
};
