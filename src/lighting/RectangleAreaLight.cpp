#include "RectangleAreaLight.h"
#include "../utilities/Constants.h"
#include <cmath>
#include <algorithm>

RectangleAreaLight::RectangleAreaLight(
    const glm::vec3& corner1, const glm::vec3& corner2, const glm::vec3& corner3,
    float constantAttenuation, float linearAttenuation, float quadraticAttenuation,
    float intensity, const glm::vec3& color)
    : AreaLight(constantAttenuation, linearAttenuation, quadraticAttenuation, intensity, color),
      corner1(corner1), corner2(corner2), corner3(corner3),
      edge1(corner2 - corner1), edge2(corner3 - corner1) {}

glm::vec3 RectangleAreaLight::SampleRandomPoint() const {
    float u = Util::randomFloat();
    float v = Util::randomFloat();
    return corner1 + (u * edge1) + (v * edge2);
}

glm::vec3 RectangleAreaLight::GetShadowRayDirection(const glm::vec3& pointFrom, const glm::vec3& sampledPointOnLightSurface) const {
    return glm::normalize(sampledPointOnLightSurface - pointFrom);
}

void RectangleAreaLight::SetCenter(const glm::vec3& center) {
    corner1 = center + glm::vec3(-1.0f, 0.0f, -1.0f);
    corner2 = center + glm::vec3(1.0f, 0.0f, -1.0f);
    corner3 = center + glm::vec3(-1.0f, 0.0f, 1.0f);
    edge1 = corner2 - corner1;
    edge2 = corner3 - corner1;
}

std::pair<glm::vec3, glm::vec3> RectangleAreaLight::GetDiffuseAndSpecularColorBlinnPhong(
    const glm::vec3& /*rayOrigin*/, const glm::vec3& rayDirection,
    const IntersectionInfo& intersectionInfo, const glm::vec3& sampledPointOnLightSurface) const
{
    glm::vec3 lightDirection = sampledPointOnLightSurface - intersectionInfo.IntersectionPoint;
    float distanceFromLight = glm::length(lightDirection);
    lightDirection = glm::normalize(lightDirection);
    float attenuatedIntensity = GetAttenuatedIntensity(distanceFromLight);

    float NdotL = glm::dot(intersectionInfo.NormalAtIntersection, lightDirection);
    float lambertianTerm = std::max(0.0f, NdotL);

    glm::vec3 diffuseColor = attenuatedIntensity * lambertianTerm * (intersectionInfo.material.DiffuseCoefficient * Color);

    glm::vec3 halfVector = glm::normalize(lightDirection - rayDirection);
    float NdotH = glm::dot(intersectionInfo.NormalAtIntersection, halfVector);
    float specularTerm = std::max(0.0f, NdotH);

    glm::vec3 specularColor = attenuatedIntensity * std::pow(specularTerm, intersectionInfo.material.SpecularExponent) * (intersectionInfo.material.SpecularCoefficient * Color);

    return {diffuseColor, specularColor};
}

std::pair<glm::vec3, glm::vec3> RectangleAreaLight::GetDiffuseAndSpecularColorCelShading(
    const glm::vec3& /*rayOrigin*/, const glm::vec3& rayDirection,
    const IntersectionInfo& intersectionInfo, const glm::vec3& sampledPointOnLightSurface) const
{
    glm::vec3 lightDirection = sampledPointOnLightSurface - intersectionInfo.IntersectionPoint;
    float distanceFromLight = glm::length(lightDirection);
    lightDirection = glm::normalize(lightDirection);
    float attenuatedIntensity = GetAttenuatedIntensity(distanceFromLight);

    float diffuseIntensity = glm::dot(intersectionInfo.NormalAtIntersection, lightDirection);
    diffuseIntensity = std::max(0.0f, diffuseIntensity);

    float quantizedDiffuse = Quantize(diffuseIntensity, 3);
    glm::vec3 diffuseColor = attenuatedIntensity * (quantizedDiffuse * intersectionInfo.material.DiffuseCoefficient) * Color;

    glm::vec3 halfVector = glm::normalize(lightDirection - rayDirection);
    float NdotH = glm::dot(intersectionInfo.NormalAtIntersection, halfVector);
    float specularTerm = std::max(0.0f, NdotH);
    specularTerm = std::pow(specularTerm, intersectionInfo.material.SpecularExponent);
    specularTerm = Quantize(specularTerm, 2);
    glm::vec3 specularColor = attenuatedIntensity * (specularTerm * intersectionInfo.material.SpecularCoefficient) * Color;

    return {diffuseColor, specularColor};
}
