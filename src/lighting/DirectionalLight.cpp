#include "DirectionalLight.h"
#include <cmath>
#include <algorithm>
#include <limits>

DirectionalLight::DirectionalLight(const glm::vec3& source, const glm::vec3& destination, float intensity, const glm::vec3& color)
    : Light(1.0f, 0.0f, 0.0f, intensity, color),
      Source(source),
      Direction(glm::normalize(destination - source)),
      DirectionFromPoint(glm::normalize(source - destination)) {}

glm::vec3 DirectionalLight::GetShadowRayDirection(const glm::vec3& /*pointFrom*/) const {
    return DirectionFromPoint;
}

std::pair<glm::vec3, glm::vec3> DirectionalLight::GetDiffuseAndSpecularColorBlinnPhongShading(
    const glm::vec3& /*rayOrigin*/, const glm::vec3& rayDirection, const IntersectionInfo& intersectionInfo) const
{
    glm::vec3 lightDirection = DirectionFromPoint;
    float distanceFromLight = glm::distance(Source, intersectionInfo.IntersectionPoint);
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

std::pair<glm::vec3, glm::vec3> DirectionalLight::GetDiffuseAndSpecularColorCelShading(
    const glm::vec3& /*rayOrigin*/, const glm::vec3& rayDirection, const IntersectionInfo& intersectionInfo) const
{
    glm::vec3 lightDirection = DirectionFromPoint;
    float distanceFromLight = glm::distance(Source, intersectionInfo.IntersectionPoint);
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

float DirectionalLight::GetMaxShadowDistance(const glm::vec3& /*shadowRayOrigin*/) const {
    return std::numeric_limits<float>::infinity();
}
