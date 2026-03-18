#pragma once

#include <glm/glm.hpp>
#include <cmath>

namespace Vec3Ext {

namespace detail {
    // Precomputed constants for Uncharted 2 tone mapping
    constexpr float A = 0.15f;
    constexpr float B = 0.50f;
    constexpr float C = 0.10f;
    constexpr float D = 0.20f;
    constexpr float E = 0.02f;
    constexpr float F = 0.30f;
    constexpr float W = 11.2f; // white point (brightest value expected in scene)

    inline float tonemap(float x) {
        return (((x * ((A * x) + (C * B))) + (D * E)) /
                ((x * ((A * x) + B)) + (D * F))) - (E / F);
    }

    inline const float ScaleFactor = 1.0f / tonemap(W);

    // Rec. 709 luminance coefficients
    inline constexpr glm::vec3 LuminanceWeights{0.2126f, 0.7152f, 0.0722f};
}

/// Applies luminance-based Reinhard tone mapping to preserve hue.
inline glm::vec3 applyReinhardToneMapping(const glm::vec3& color) {
    float luminance = glm::dot(color, detail::LuminanceWeights);
    float mappedLuminance = luminance / (1.0f + luminance);
    return color * (mappedLuminance / (luminance + 1e-6f));
}

/// Applies gamma correction to the vector.
/// @param gamma The gamma value (default is 2.2).
inline glm::vec3 applyGammaCorrection(const glm::vec3& color, float gamma = 2.2f) {
    float invGamma = 1.0f / gamma;
    return glm::vec3(
        std::pow(color.x, invGamma),
        std::pow(color.y, invGamma),
        std::pow(color.z, invGamma)
    );
}

/// Applies luminance-based Uncharted 2 tone mapping to preserve hue.
inline glm::vec3 applyUncharted2Tonemap(const glm::vec3& color) {
    float luminance = glm::dot(color, detail::LuminanceWeights);
    float mappedLuminance = detail::tonemap(luminance) * detail::ScaleFactor;
    return color * (mappedLuminance / (luminance + 1e-6f));
}

/// Applies a fast approximation of gamma correction to the vector using square root.
inline glm::vec3 fastGammaCorrect(const glm::vec3& color) {
    return glm::vec3(
        std::sqrt(color.x),
        std::sqrt(color.y),
        std::sqrt(color.z)
    );
}

} // namespace Vec3Ext
