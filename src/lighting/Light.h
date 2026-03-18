#pragma once

#include "../core/IntersectionInfo.h"
#include <glm/glm.hpp>
#include <limits>
#include <utility>

class Light {
protected:
    float ConstantAttenuation;
    float LinearAttenuation;
    float QuadraticAttenuation;
    float Intensity;
    glm::vec3 Color;

    Light(float constantAttenuation, float linearAttenuation, float quadraticAttenuation,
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
    virtual ~Light() = default;

    virtual glm::vec3 GetShadowRayDirection(const glm::vec3& pointFrom) const = 0;

    virtual std::pair<glm::vec3, glm::vec3> GetDiffuseAndSpecularColorBlinnPhongShading(
        const glm::vec3& rayOrigin, const glm::vec3& rayDirection, const IntersectionInfo& intersectionInfo) const = 0;

    virtual std::pair<glm::vec3, glm::vec3> GetDiffuseAndSpecularColorCelShading(
        const glm::vec3& rayOrigin, const glm::vec3& rayDirection, const IntersectionInfo& intersectionInfo) const = 0;

    virtual float GetMaxShadowDistance(const glm::vec3& shadowRayOrigin) const = 0;
};
