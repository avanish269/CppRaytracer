#pragma once

#include "Light.h"

class DirectionalLight : public Light {
private:
    glm::vec3 Source;
    glm::vec3 Direction;
    glm::vec3 DirectionFromPoint;

    inline float Quantize(float value, int levels) const {
        float step = 1.0f / levels;
        return std::floor(value / step) * step;
    }

public:
    DirectionalLight(const glm::vec3& source, const glm::vec3& destination, float intensity, const glm::vec3& color);

    glm::vec3 GetShadowRayDirection(const glm::vec3& pointFrom) const override;

    std::pair<glm::vec3, glm::vec3> GetDiffuseAndSpecularColorBlinnPhongShading(
        const glm::vec3& rayOrigin, const glm::vec3& rayDirection, const IntersectionInfo& intersectionInfo) const override;

    std::pair<glm::vec3, glm::vec3> GetDiffuseAndSpecularColorCelShading(
        const glm::vec3& rayOrigin, const glm::vec3& rayDirection, const IntersectionInfo& intersectionInfo) const override;

    float GetMaxShadowDistance(const glm::vec3& shadowRayOrigin) const override;
};
