#pragma once

#include <glm/glm.hpp>
#include <limits>

class SceneObject; // forward declaration

#include "Material.h"

struct IntersectionInfo {
    float TForIntersection = std::numeric_limits<float>::infinity();
    glm::vec3 IntersectionPoint{0.0f};
    glm::vec3 NormalAtIntersection{0.0f};
    Material material;
    const SceneObject* sceneObject = nullptr;
    bool isEntering = true;

    void copy(const IntersectionInfo& other) {
        TForIntersection = other.TForIntersection;
        IntersectionPoint = other.IntersectionPoint;
        NormalAtIntersection = other.NormalAtIntersection;
        material = other.material;
        sceneObject = other.sceneObject;
        isEntering = other.isEntering;
    }
};
