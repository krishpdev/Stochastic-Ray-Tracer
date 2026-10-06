#pragma once

#include "math/ray.hpp"
#include "math/vec3.hpp"
#include <algorithm>
#include <limits>

namespace srt {

struct AABB {
    Vec3 min{std::numeric_limits<float>::infinity()};
    Vec3 max{-std::numeric_limits<float>::infinity()};

    AABB() = default;
    AABB(const Vec3& min_, const Vec3& max_) : min(min_), max(max_) {}

    void expand(const Vec3& p) {
        min = min_vec(min, p);
        max = max_vec(max, p);
    }

    void expand(const AABB& box) {
        min = min_vec(min, box.min);
        max = max_vec(max, box.max);
    }

    Vec3 centroid() const {
        return 0.5f * (min + max);
    }

    int longest_axis() const {
        Vec3 extent = max - min;
        if (extent.x >= extent.y && extent.x >= extent.z) return 0;
        if (extent.y >= extent.z) return 1;
        return 2;
    }

    bool hit(const Ray& r, float t_min, float t_max) const {
        for (int a = 0; a < 3; ++a) {
            float inv_d = 1.0f / r.direction[a];
            float t0 = (min[a] - r.origin[a]) * inv_d;
            float t1 = (max[a] - r.origin[a]) * inv_d;
            if (inv_d < 0.0f) std::swap(t0, t1);
            t_min = t0 > t_min ? t0 : t_min;
            t_max = t1 < t_max ? t1 : t_max;
            if (t_max <= t_min) return false;
        }
        return true;
    }

    static AABB surrounding(const AABB& a, const AABB& b) {
        return AABB(min_vec(a.min, b.min), max_vec(a.max, b.max));
    }
};

} // namespace srt
