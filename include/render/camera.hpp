#pragma once

#include "math/ray.hpp"
#include "math/rng.hpp"
#include "math/vec3.hpp"
#include <cmath>

namespace srt {

class Camera {
public:
    Camera() = default;

    Camera(const Vec3& look_from,
           const Vec3& look_at,
           const Vec3& vup,
           float vfov_degrees,
           float aspect_ratio,
           float aperture = 0.0f,
           float focus_dist = 1.0f) {
        constexpr float kPi = 3.14159265358979323846f;
        float theta = vfov_degrees * (kPi / 180.0f);
        float h = std::tan(theta * 0.5f);
        float viewport_height = 2.0f * h;
        float viewport_width = aspect_ratio * viewport_height;

        w_ = normalize(look_from - look_at);
        u_ = normalize(cross(vup, w_));
        v_ = cross(w_, u_);

        origin_ = look_from;
        horizontal_ = focus_dist * viewport_width * u_;
        vertical_ = focus_dist * viewport_height * v_;
        lower_left_corner_ = origin_ - 0.5f * horizontal_ - 0.5f * vertical_ - focus_dist * w_;
        lens_radius_ = aperture * 0.5f;
    }

    Ray get_ray(float s, float t, RNG& rng) const {
        Vec3 rd = lens_radius_ * rng.random_in_unit_disk();
        Vec3 offset = u_ * rd.x + v_ * rd.y;
        Vec3 dir = lower_left_corner_ + s * horizontal_ + t * vertical_ - origin_ - offset;
        return Ray(origin_ + offset, normalize(dir));
    }

private:
    Vec3 origin_;
    Vec3 lower_left_corner_;
    Vec3 horizontal_;
    Vec3 vertical_;
    Vec3 u_, v_, w_;
    float lens_radius_ = 0.0f;
};

} // namespace srt
