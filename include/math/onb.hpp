#pragma once

#include "math/vec3.hpp"
#include <cmath>

namespace srt {

struct ONB {
    Vec3 u;
    Vec3 v;
    Vec3 w;

    void build_from_w(const Vec3& n) {
        w = normalize(n);
        Vec3 a = (std::fabs(w.x) > 0.9f) ? Vec3(0.0f, 1.0f, 0.0f) : Vec3(1.0f, 0.0f, 0.0f);
        v = normalize(cross(w, a));
        u = cross(w, v);
    }

    Vec3 local(const Vec3& a) const {
        return a.x * u + a.y * v + a.z * w;
    }
};

} // namespace srt
