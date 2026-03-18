#pragma once

#include "../core/IntersectionInfo.h"
#include <glm/glm.hpp>
#include <utility>

class AreaLight {
protected:
    float ConstantAttenuation;
    float LinearAttenuation;
    float QuadraticAttenuation;
    float Intensity;
    glm::vec3 Color;

    AreaLight(float constantAttenuation, float linearAttenuation, float quadraticAttenuation,
              float intensity, const glm::vec3& color)
        : ConstantAttenuation(constantAttenuation), LinearAttenuation(linearAttenuation),
          QuadraticAttenuation(quadraticAttenuation), Intensity(intensity), Color(color) {}

    inline float GetAttenuatedIntensity(float distance) const {
        float attenuation = ConstantAttenuation +
            (LinearAttenuation * distance) +
            (QuadraticAttenuation * distance * distance);
        return Intensity / attenuation;
    }

public:
    virtual ~AreaLight() = default;

    virtual glm::vec3 SampleRandomPoint() const = 0;

    virtual glm::vec3 GetShadowRayDirection(const glm::vec3& pointFrom, const glm::vec3& sampledPointOnLightSurface) const = 0;

    virtual std::pair<glm::vec3, glm::vec3> GetDiffuseAndSpecularColorBlinnPhong(
        const glm::vec3& rayOrigin, const glm::vec3& rayDirection,
        const IntersectionInfo& intersectionInfo, const glm::vec3& sampledPointOnLightSurface) const = 0;

    virtual std::pair<glm::vec3, glm::vec3> GetDiffuseAndSpecularColorCelShading(
        const glm::vec3& rayOrigin, const glm::vec3& rayDirection,
        const IntersectionInfo& intersectionInfo, const glm::vec3& sampledPointOnLightSurface) const = 0;

    float GetMaxShadowDistance(const glm::vec3& shadowRayOrigin, const glm::vec3& sampledPointOnLightSurface) const {
        return glm::distance(sampledPointOnLightSurface, shadowRayOrigin);
    }
};
