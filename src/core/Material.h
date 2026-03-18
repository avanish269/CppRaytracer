#pragma once

#include <glm/glm.hpp>

struct Material {
    glm::vec3 DiffuseCoefficient{0.0f};
    glm::vec3 SpecularCoefficient{0.0f};
    glm::vec3 AmbientCoefficient{0.0f};
    float SpecularExponent = 0.0f;
    float Reflectivity = 0.0f;
    float Transparency = 0.0f;
    float RefractiveIndex = 1.0f;
};
