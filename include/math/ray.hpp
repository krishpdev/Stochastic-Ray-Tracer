#pragma once

#include "math/vec3.hpp"

namespace srt {

struct Ray {
    Vec3 origin;
    Vec3 direction;

    constexpr Ray() = default;
    constexpr Ray(const Vec3& origin_, const Vec3& direction_)
        : origin(origin_), direction(direction_) {}

    constexpr Vec3 at(float t) const {
        return origin + t * direction;
    }
};

} // namespace srt
