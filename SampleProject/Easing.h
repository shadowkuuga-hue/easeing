#pragma once
#include <cmath>

enum class EaseType {
    Linear,
    EaseOut,
    EaseInOut,
    Bounce
};

inline float ApplyEase(float t, EaseType type) {
    switch (type) {
    case EaseType::Linear:
        return t;

    case EaseType::EaseOut:
        return 1.0f - std::pow(1.0f - t, 3.0f);

    case EaseType::EaseInOut:
        return t * t * (3.0f - 2.0f * t);

    case EaseType::Bounce:
        return std::abs(std::sin(6.28f * t) * (1.0f - t));
    }
    return t;
}