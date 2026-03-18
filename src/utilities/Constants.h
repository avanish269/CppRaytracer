#pragma once

#include <glm/glm.hpp>
#include <random>

namespace Constants {
    constexpr int MaxDepth = 6;
    constexpr float ShadowIntensity = 1.0f;
    constexpr float Epsilon = 1e-6f;
    constexpr float Offset = 5.5e-3f;
    constexpr float Offset1e3f = 1e-3f;
    constexpr float Offset1e4f = 1e-4f;
    constexpr float PI = 3.14159265358979323846f;
    inline const glm::vec3 Background(0.0f);

    // Runtime-adjustable quality settings (start in preview mode)
    inline int NumberOfSamplesForAreaLight = 2;
    inline int NumberOfSamplesPerPixel = 1;
}

namespace Util {
    inline float randomFloat() {
        thread_local std::mt19937 gen(std::random_device{}());
        thread_local std::uniform_real_distribution<float> dist(0.0f, 1.0f);
        return dist(gen);
    }
}
