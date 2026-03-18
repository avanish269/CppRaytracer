#include "Scene.h"
#include "../geometry/Sphere.h"
#include "../geometry/Plane.h"
#include "../geometry/Cuboid.h"
#include "../geometry/Cylinder.h"
#include "../geometry/Hemisphere.h"
#include "../lighting/PointLight.h"
#include "../lighting/DirectionalLight.h"
#include "../lighting/RectangleAreaLight.h"
#include "../utilities/Constants.h"
#include <cmath>
#include <algorithm>
#include <limits>

Scene::Scene()
    : ambientColor(0.005f, 0.005f, 0.005f)
{
    CreateScene();
}

void Scene::SetAreaLightPosition(const glm::vec3& center) {
    if (!areaLights.empty()) {
        static_cast<RectangleAreaLight*>(areaLights[0].get())->SetCenter(center);
    }
}

void Scene::CreateScene() {
    Material white{
        glm::vec3(0.8f, 0.8f, 0.8f),    // White albedo of the floor
        glm::vec3(0.02f, 0.02f, 0.02f), // Water F₀ specular
        glm::vec3(0.05f, 0.05f, 0.05f), // Subtle ambient
        200.0f,                           // Smooth wet surface
        0.3f,                             // Fresnel average for wet floor
        0.0f,                             // Opaque
        1.33f                             // Refractive index of water
    };

    [[maybe_unused]] Material wetWhiteFloor{
        glm::vec3(0.7f, 0.7f, 0.7f),    // slightly reduced diffuse
        glm::vec3(0.02f, 0.02f, 0.02f), // boosted specular to fake fresnel
        glm::vec3(0.1f, 0.1f, 0.1f),
        200.0f,                          // sharper specular for smooth wet floor
        0.7f,
        0.0f,
        1.33f
    };

    Material darkBrown{
        glm::vec3(0.14f, 0.09f, 0.05f),     // 35% of dark brown base color
        glm::vec3(0.08f, 0.08f, 0.08f),     // Glass F₀ specular
        glm::vec3(0.02f, 0.01f, 0.005f),    // Subtle brown ambient
        300.0f,                               // Sharp glass-like highlight
        0.08f,                                // Glass F₀ reflectivity
        0.65f,                                // 65% of light passes through
        1.52f                                 // Refractive index of glass
    };

    [[maybe_unused]] Material solidDarkBrownGlass{
        glm::vec3(0.2f, 0.1f, 0.05f),
        glm::vec3(0.08f, 0.08f, 0.08f),
        glm::vec3(0.02f, 0.01f, 0.005f),
        300.0f,
        0.08f,    // ~8% reflection at normal incidence (glass-like)
        0.92f,    // 1 - Reflectivity
        1.5f
    };

    Material silver{
        glm::vec3(0.43f, 0.42f, 0.40f),     // 45% of Silver F₀ (diffuse half of 90%)
        glm::vec3(0.43f, 0.42f, 0.40f),     // 45% of Silver F₀ (specular half of 90%)
        glm::vec3(0.05f, 0.05f, 0.05f),     // Subtle ambient
        51.2f,                                // Polished silver
        0.9f,                                 // 90% reflected
        0.0f,                                 // Opaque
        1.0f                                  // N/A for opaque metal
    };

    [[maybe_unused]] Material silverPlate{
        glm::vec3(0.0f, 0.0f, 0.0f),
        glm::vec3(0.95f, 0.93f, 0.88f),
        glm::vec3(0.0f, 0.0f, 0.0f),
        400.0f,
        0.95f,
        0.0f,
        0.0f
    };

    Material gold{
        glm::vec3(0.45f, 0.32f, 0.13f),     // 45% of Gold F₀ (diffuse half of 90%)
        glm::vec3(0.45f, 0.32f, 0.13f),     // 45% of Gold F₀ (specular half of 90%)
        glm::vec3(0.05f, 0.04f, 0.015f),    // Subtle gold ambient
        51.2f,                                // Polished gold
        0.9f,                                 // 90% reflected
        0.0f,                                 // Opaque
        1.0f                                  // N/A for opaque metal
    };

    [[maybe_unused]] Material goldBowl{
        glm::vec3(0.0f, 0.0f, 0.0f),
        glm::vec3(1.0f, 0.71f, 0.29f),
        glm::vec3(0.0f, 0.0f, 0.0f),
        300.0f,
        1.0f,
        0.0f,
        0.0f
    };

    Material glass{
        glm::vec3(0.23f, 0.28f, 0.30f),     // 35% of light blue base color
        glm::vec3(0.08f, 0.08f, 0.08f),     // Glass F₀ specular
        glm::vec3(0.01f, 0.01f, 0.01f),     // Minimal ambient
        96.0f,                                // Shiny glass
        0.08f,                                // Glass F₀ reflectivity
        0.65f,                                // 65% of light passes through
        1.52f                                 // Refractive index of glass
    };

    [[maybe_unused]] Material colorlessGlass{
        glm::vec3(0.0f, 0.0f, 0.0f),
        glm::vec3(0.08f, 0.08f, 0.08f),
        glm::vec3(0.0f, 0.0f, 0.0f),
        300.0f,
        0.08f,
        0.92f,
        1.5f
    };

    Material colorlessWater{
        glm::vec3(0.0f, 0.0f, 0.0f),    // No diffuse for colorless water
        glm::vec3(0.02f, 0.02f, 0.02f), // Water F₀ specular
        glm::vec3(0.0f, 0.0f, 0.0f),    // No ambient
        150.0f,                           // Smooth water surface
        0.02f,                            // Water F₀ reflectivity
        0.95f,                            // High transparency
        1.33f                             // Water refractive index
    };

    Material wineRedWater{
        glm::vec3(0.5f, 0.0f, 0.0f),    // Wine-red hue
        glm::vec3(0.02f, 0.02f, 0.02f), // Water F₀ specular
        glm::vec3(0.0f, 0.0f, 0.0f),    // No ambient
        150.0f,                           // Smooth water surface
        0.02f,                            // Water F₀ reflectivity
        0.95f,                            // High transparency
        1.33f                             // Water refractive index
    };

    Material brightOrangeWater{
        glm::vec3(1.0f, 0.5f, 0.0f),    // Bright-orange hue
        glm::vec3(0.02f, 0.02f, 0.02f), // Water F₀ specular
        glm::vec3(0.0f, 0.0f, 0.0f),    // No ambient
        150.0f,                           // Smooth water surface
        0.02f,                            // Water F₀ reflectivity
        0.95f,                            // High transparency
        1.33f                             // Water refractive index
    };

    Material lemonYellowWater{
        glm::vec3(1.0f, 1.0f, 0.0f),    // Lemon-yellow hue
        glm::vec3(0.02f, 0.02f, 0.02f), // Water F₀ specular
        glm::vec3(0.0f, 0.0f, 0.0f),    // No ambient
        150.0f,                           // Smooth water surface
        0.02f,                            // Water F₀ reflectivity
        0.95f,                            // High transparency
        1.33f                             // Water refractive index
    };

    // Back left bright yellow light
    lights.push_back(std::make_unique<DirectionalLight>(
        glm::vec3(-37.5f, 101.0f, -187.5f),
        glm::vec3(0.0f, 26.0f, -150.0f),
        1.0f,
        glm::vec3(1.0f, 1.0f, 0.0f)));

    // Back right bright yellow light
    lights.push_back(std::make_unique<DirectionalLight>(
        glm::vec3(37.5f, 101.0f, -187.5f),
        glm::vec3(0.0f, 26.0f, -150.0f),
        1.0f,
        glm::vec3(1.0f, 1.0f, 0.0f)));

    // Front left bright cyan light
    lights.push_back(std::make_unique<DirectionalLight>(
        glm::vec3(-37.5f, 101.0f, -112.5f),
        glm::vec3(0.0f, 26.0f, -150.0f),
        1.0f,
        glm::vec3(0.0f, 1.0f, 1.0f)));

    // Front right bright cyan light
    lights.push_back(std::make_unique<DirectionalLight>(
        glm::vec3(37.5f, 101.0f, -112.5f),
        glm::vec3(0.0f, 26.0f, -150.0f),
        1.0f,
        glm::vec3(0.0f, 1.0f, 1.0f)));

    glm::vec3 areaCorner1(-1.0f, 36.0f, -151.0f); // Top-left
    glm::vec3 areaCorner2(1.0f, 36.0f, -151.0f);  // Top-right
    glm::vec3 areaCorner3(-1.0f, 36.0f, -149.0f); // Bottom-left

    // Center bright white light
    areaLights.push_back(std::make_unique<RectangleAreaLight>(
        areaCorner1, areaCorner2, areaCorner3,
        1.0f, 0.0f, 0.0f,
        2.0f,
        glm::vec3(1.0f, 1.0f, 1.0f)));

    // Floor
    sceneObjects.push_back(std::make_unique<Plane>(
        glm::vec3(0.0f, -50.0f, -150.0f),
        glm::vec3(0.0f, 1.0f, 0.0f),
        glm::vec3(50.0f, 0.0f, 0.0f),
        glm::vec3(0.0f, 0.0f, 50.0f),
        white));

    // Tabletop
    sceneObjects.push_back(std::make_unique<Cuboid>(
        glm::vec3(-37.5f, 25.0f, -187.5f),
        glm::vec3(-37.5f, 25.0f, -112.5f),
        glm::vec3(-37.5f, 26.0f, -187.5f),
        glm::vec3(-37.5f, 26.0f, -112.5f),
        glm::vec3(37.5f, 25.0f, -187.5f),
        glm::vec3(37.5f, 25.0f, -112.5f),
        glm::vec3(37.5f, 26.0f, -187.5f),
        glm::vec3(37.5f, 26.0f, -112.5f),
        75.0f, 1.0f, 75.0f,
        darkBrown));

    // Back left leg
    sceneObjects.push_back(std::make_unique<Cuboid>(
        glm::vec3(-35.5f, 25.0f, -185.5f),
        glm::vec3(-37.5f, 25.0f, -185.5f),
        glm::vec3(-35.5f, -50.0f, -185.5f),
        glm::vec3(-37.5f, -50.0f, -185.5f),
        glm::vec3(-35.5f, 25.0f, -187.5f),
        glm::vec3(-37.5f, 25.0f, -187.5f),
        glm::vec3(-35.5f, -50.0f, -187.5f),
        glm::vec3(-37.5f, -50.0f, -187.5f),
        2.0f, 75.0f, 2.0f,
        darkBrown));

    // Back right leg
    sceneObjects.push_back(std::make_unique<Cuboid>(
        glm::vec3(35.5f, 25.0f, -185.5f),
        glm::vec3(37.5f, 25.0f, -185.5f),
        glm::vec3(35.5f, -50.0f, -185.5f),
        glm::vec3(37.5f, -50.0f, -185.5f),
        glm::vec3(35.5f, 25.0f, -187.5f),
        glm::vec3(37.5f, 25.0f, -187.5f),
        glm::vec3(35.5f, -50.0f, -187.5f),
        glm::vec3(37.5f, -50.0f, -187.5f),
        2.0f, 75.0f, 2.0f,
        darkBrown));

    // Front left leg
    sceneObjects.push_back(std::make_unique<Cuboid>(
        glm::vec3(-35.5f, 25.0f, -112.5f),
        glm::vec3(-37.5f, 25.0f, -112.5f),
        glm::vec3(-35.5f, -50.0f, -112.5f),
        glm::vec3(-37.5f, -50.0f, -112.5f),
        glm::vec3(-35.5f, 25.0f, -114.5f),
        glm::vec3(-37.5f, 25.0f, -114.5f),
        glm::vec3(-35.5f, -50.0f, -114.5f),
        glm::vec3(-37.5f, -50.0f, -114.5f),
        2.0f, 75.0f, 2.0f,
        darkBrown));

    // Front right leg
    sceneObjects.push_back(std::make_unique<Cuboid>(
        glm::vec3(35.5f, 25.0f, -112.5f),
        glm::vec3(37.5f, 25.0f, -112.5f),
        glm::vec3(35.5f, -50.0f, -112.5f),
        glm::vec3(37.5f, -50.0f, -112.5f),
        glm::vec3(35.5f, 25.0f, -114.5f),
        glm::vec3(37.5f, 25.0f, -114.5f),
        glm::vec3(35.5f, -50.0f, -114.5f),
        glm::vec3(37.5f, -50.0f, -114.5f),
        2.0f, 75.0f, 2.0f,
        darkBrown));

    // Plate
    sceneObjects.push_back(std::make_unique<Cylinder>(
        glm::vec3(0.0f, 26.0f, -150.0f),
        glm::vec3(0.0f, 27.0f, -150.0f),
        10.0f,
        silver,
        0.0f));

    // Bowl
    sceneObjects.push_back(std::make_unique<Hemisphere>(
        glm::vec3(0.0f, 32.0f, -150.0f),
        glm::vec3(0.0f, -1.0f, 0.0f),
        5.0f,
        gold,
        0.25f));

    // Front tumbler
    sceneObjects.push_back(std::make_unique<Cylinder>(
        glm::vec3(0.0f, 26.5f, -137.0f),
        glm::vec3(0.0f, 36.5f, -137.0f),
        3.0f,
        glass,
        1.0f));

    // Create fluid inside front tumbler (inner cylinder)
    sceneObjects.push_back(std::make_unique<Cylinder>(
        glm::vec3(0.0f, 26.5f, -137.0f),
        glm::vec3(0.0f, 31.5f, -137.0f),
        1.5f,
        colorlessWater,
        0.0f));

    // Back tumbler
    sceneObjects.push_back(std::make_unique<Cylinder>(
        glm::vec3(0.0f, 26.5f, -163.0f),
        glm::vec3(0.0f, 36.5f, -163.0f),
        3.0f,
        glass,
        1.0f));

    // Create fluid inside back tumbler (inner cylinder)
    sceneObjects.push_back(std::make_unique<Cylinder>(
        glm::vec3(0.0f, 26.5f, -163.0f),
        glm::vec3(0.0f, 31.5f, -163.0f),
        1.5f,
        wineRedWater,
        0.0f));

    // Left tumbler
    sceneObjects.push_back(std::make_unique<Cylinder>(
        glm::vec3(-13.0f, 26.5f, -150.0f),
        glm::vec3(-13.0f, 36.5f, -150.0f),
        3.0f,
        glass,
        1.0f));

    // Create fluid inside left tumbler (inner cylinder)
    sceneObjects.push_back(std::make_unique<Cylinder>(
        glm::vec3(-13.0f, 26.5f, -150.0f),
        glm::vec3(-13.0f, 31.5f, -150.0f),
        1.5f,
        brightOrangeWater,
        0.0f));

    // Right tumbler
    sceneObjects.push_back(std::make_unique<Cylinder>(
        glm::vec3(13.0f, 26.5f, -150.0f),
        glm::vec3(13.0f, 36.5f, -150.0f),
        3.0f,
        glass,
        1.0f));

    // Create fluid inside right tumbler (inner cylinder)
    sceneObjects.push_back(std::make_unique<Cylinder>(
        glm::vec3(13.0f, 26.5f, -150.0f),
        glm::vec3(13.0f, 31.5f, -150.0f),
        1.5f,
        lemonYellowWater,
        0.0f));
}

bool Scene::CheckIntersection(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, IntersectionInfo& intersectionInfo) const {
    float nearestDist = std::numeric_limits<float>::infinity();
    intersectionInfo = IntersectionInfo{};
    bool doesIntersect = false;

    for (const auto& sceneObject : sceneObjects) {
        IntersectionInfo info;
        if (sceneObject->CheckIntersection(rayOrigin, rayDirection, info)
            && info.TForIntersection < nearestDist) {
            doesIntersect = true;
            nearestDist = info.TForIntersection;
            intersectionInfo.copy(info);
        }
    }

    return doesIntersect;
}

bool Scene::CheckIntersection(const glm::vec3& rayOrigin, const glm::vec3& rayDirection) const {
    for (const auto& sceneObject : sceneObjects) {
        IntersectionInfo info;
        if (sceneObject->CheckIntersection(rayOrigin, rayDirection, info))
            return true;
    }
    return false;
}

bool Scene::CheckIntersection(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, float maxDistance) const {
    for (const auto& sceneObject : sceneObjects) {
        IntersectionInfo info;
        if (sceneObject->CheckIntersection(rayOrigin, rayDirection, info)
            && info.TForIntersection < maxDistance)
            return true;
    }
    return false;
}

float Scene::ComputeShadowTransmittance(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, float maxDistance) const {
    // Fast path: if nothing is hit at all, fully lit
    if (!CheckIntersection(rayOrigin, rayDirection, maxDistance))
        return 1.0f;

    // Single pass: collect all hits from all objects
    constexpr int MAX_SHADOW_HITS = 32;
    ShadowHit allHits[MAX_SHADOW_HITS];
    int totalHits = 0;

    for (const auto& sceneObject : sceneObjects) {
        int remaining = MAX_SHADOW_HITS - totalHits;
        if (remaining <= 0) break;
        int n = sceneObject->CollectAllHits(rayOrigin, rayDirection, allHits + totalHits, remaining);
        totalHits += n;
    }

    // Filter hits beyond maxDistance and sort by t (insertion sort for small arrays)
    float transmittance = 1.0f;
    for (int i = 0; i < totalHits; i++) {
        if (allHits[i].t >= maxDistance)
            continue;
        if (allHits[i].transparency <= 0.0f)
            return 0.0f;
        transmittance *= allHits[i].transparency;
        if (transmittance < Constants::Epsilon)
            return 0.0f;
    }

    return transmittance;
}

glm::vec3 Scene::RayCast(const glm::vec3& rayOrigin, const glm::vec3& rayDirection, int depth) const {
    if (depth > Constants::MaxDepth)
        return Constants::Background;

    IntersectionInfo intersectionInfo;
    if (CheckIntersection(rayOrigin, rayDirection, intersectionInfo)) {
        glm::vec3 ambientIlluminance = ambientColor * intersectionInfo.material.AmbientCoefficient;
        glm::vec3 diffuseIlluminance(0.0f);
        glm::vec3 specularIlluminance(0.0f);
        glm::vec3 totalIlluminance(0.0f);

        float rayDotNormal = glm::dot(rayDirection, intersectionInfo.NormalAtIntersection);
        float offset = Constants::Offset + intersectionInfo.sceneObject->Thickness;
        glm::vec3 shadowRayOrigin = intersectionInfo.IntersectionPoint + (intersectionInfo.NormalAtIntersection * offset);

        for (const auto& light : lights) {
            glm::vec3 shadowRayDirection = light->GetShadowRayDirection(shadowRayOrigin);
            auto [diffuseColor, specularColor] = light->GetDiffuseAndSpecularColorBlinnPhongShading(rayOrigin, rayDirection, intersectionInfo);
            //auto [diffuseColor, specularColor] = light->GetDiffuseAndSpecularColorCelShading(rayOrigin, rayDirection, intersectionInfo);

            float maxShadowDist = light->GetMaxShadowDistance(shadowRayOrigin);
            // Old: binary shadow test
            //if (CheckIntersection(shadowRayOrigin, shadowRayDirection, maxShadowDist)) {
            //    diffuseColor *= (1.0f - Constants::ShadowIntensity);
            //    specularColor *= (1.0f - Constants::ShadowIntensity);
            //}
            float transmittance = ComputeShadowTransmittance(shadowRayOrigin, shadowRayDirection, maxShadowDist);
            diffuseColor *= transmittance;
            specularColor *= transmittance;

            diffuseIlluminance += diffuseColor;
            specularIlluminance += specularColor;
        }

        for (const auto& areaLight : areaLights) {
            if (!areaLightEnabled) break;
            glm::vec3 sampleDiffuseColor(0.0f);
            glm::vec3 sampleSpecularColor(0.0f);

            for (int i = 0; i < Constants::NumberOfSamplesForAreaLight; i++) {
                glm::vec3 sampledPointOnLightSurface = areaLight->SampleRandomPoint();
                glm::vec3 shadowRayDirection = areaLight->GetShadowRayDirection(shadowRayOrigin, sampledPointOnLightSurface);
                auto [diffuseColor, specularColor] = areaLight->GetDiffuseAndSpecularColorBlinnPhong(rayOrigin, rayDirection, intersectionInfo, sampledPointOnLightSurface);
                //auto [diffuseColor, specularColor] = areaLight->GetDiffuseAndSpecularColorCelShading(rayOrigin, rayDirection, intersectionInfo, sampledPointOnLightSurface);

                float maxShadowDist = areaLight->GetMaxShadowDistance(shadowRayOrigin, sampledPointOnLightSurface);
                // Old: binary shadow test
                //if (CheckIntersection(shadowRayOrigin, shadowRayDirection, maxShadowDist)) {
                //    diffuseColor *= (1.0f - Constants::ShadowIntensity);
                //    specularColor *= (1.0f - Constants::ShadowIntensity);
                //}
                float transmittance = ComputeShadowTransmittance(shadowRayOrigin, shadowRayDirection, maxShadowDist);
                diffuseColor *= transmittance;
                specularColor *= transmittance;

                sampleDiffuseColor += diffuseColor;
                sampleSpecularColor += specularColor;
            }

            diffuseIlluminance += sampleDiffuseColor / static_cast<float>(Constants::NumberOfSamplesForAreaLight);
            specularIlluminance += sampleSpecularColor / static_cast<float>(Constants::NumberOfSamplesForAreaLight);
        }

        float localWeight = 1.0f - intersectionInfo.material.Reflectivity - intersectionInfo.material.Transparency;
        totalIlluminance += localWeight * (ambientIlluminance + diffuseIlluminance + specularIlluminance);

        if (intersectionInfo.material.Reflectivity > 0) {
            glm::vec3 reflectedRayDirection = glm::normalize(rayDirection - (2.0f * rayDotNormal * intersectionInfo.NormalAtIntersection));
            glm::vec3 reflectedRayOrigin = intersectionInfo.IntersectionPoint + (intersectionInfo.NormalAtIntersection * offset);
            totalIlluminance += intersectionInfo.material.Reflectivity * RayCast(reflectedRayOrigin, reflectedRayDirection, depth + 1);
        }

        if (intersectionInfo.material.Transparency > 0) {
            // Old: always assumed entering
            //float eta = 1.0f / intersectionInfo.material.RefractiveIndex;
            //float cosi = -rayDotNormal;

            // Normal is always flipped toward ray by geometry.
            // For Snell's law we need the normal on the side the ray is coming from.
            // Entering: air→object, eta = n_air/n_obj = 1/n, normal = as-is (toward ray)
            // Exiting:  object→air, eta = n_obj/n_air = n, normal = as-is (toward ray, which is into the object)
            float eta;
            if (intersectionInfo.isEntering) {
                eta = 1.0f / intersectionInfo.material.RefractiveIndex;
            } else {
                eta = intersectionInfo.material.RefractiveIndex;
            }

            // Normal always faces toward the ray (geometry flipped it)
            glm::vec3 n = intersectionInfo.NormalAtIntersection;
            float cosi = -glm::dot(rayDirection, n);
            float k = 1.0f - (eta * eta * (1.0f - (cosi * cosi)));

            if (k > 0) { // k < 0 means TIR
                glm::vec3 refractedRayDirection =
                    glm::normalize((eta * rayDirection) + (((eta * cosi) - std::sqrt(k)) * n));
                // Push origin past the surface in the refracted direction
                glm::vec3 refractedRayOrigin = intersectionInfo.IntersectionPoint - (n * offset);
                glm::vec3 refractedColor = intersectionInfo.material.Transparency * RayCast(refractedRayOrigin, refractedRayDirection, depth + 1);

                // Tint refracted light by material color (absorption approximation)
                if (intersectionInfo.isEntering && glm::length(intersectionInfo.material.DiffuseCoefficient) > Constants::Epsilon)
                    refractedColor *= intersectionInfo.material.DiffuseCoefficient;

                totalIlluminance += refractedColor;
            } else {
                // Total internal reflection
                glm::vec3 reflectedRayDirection = glm::normalize(rayDirection - (2.0f * rayDotNormal * intersectionInfo.NormalAtIntersection));
                glm::vec3 reflectedRayOrigin = intersectionInfo.IntersectionPoint + (intersectionInfo.NormalAtIntersection * offset);
                totalIlluminance += intersectionInfo.material.Transparency * RayCast(reflectedRayOrigin, reflectedRayDirection, depth + 1);
            }
        }

        return totalIlluminance;
    }

    return Constants::Background;
}
