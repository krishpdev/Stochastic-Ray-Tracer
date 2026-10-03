#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>

namespace srt {

struct Vec3 {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;

    constexpr Vec3() = default;
    constexpr Vec3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    explicit constexpr Vec3(float v) : x(v), y(v), z(v) {}

    constexpr float operator[](std::size_t i) const {
        return i == 0 ? x : (i == 1 ? y : z);
    }

    float& operator[](std::size_t i) {
        return i == 0 ? x : (i == 1 ? y : z);
    }

    constexpr Vec3 operator-() const { return Vec3(-x, -y, -z); }

    constexpr Vec3& operator+=(const Vec3& v) {
        x += v.x; y += v.y; z += v.z;
        return *this;
    }

    constexpr Vec3& operator-=(const Vec3& v) {
        x -= v.x; y -= v.y; z -= v.z;
        return *this;
    }

    constexpr Vec3& operator*=(float t) {
        x *= t; y *= t; z *= t;
        return *this;
    }

    constexpr Vec3& operator*=(const Vec3& v) {
        x *= v.x; y *= v.y; z *= v.z;
        return *this;
    }

    constexpr Vec3& operator/=(float t) {
        return *this *= (1.0f / t);
    }

    constexpr float length_squared() const {
        return x * x + y * y + z * z;
    }

    float length() const {
        return std::sqrt(length_squared());
    }

    bool near_zero(float eps = 1e-6f) const {
        return std::fabs(x) < eps && std::fabs(y) < eps && std::fabs(z) < eps;
    }
};

using Color = Vec3;

inline constexpr Vec3 operator+(const Vec3& a, const Vec3& b) {
    return Vec3(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline constexpr Vec3 operator-(const Vec3& a, const Vec3& b) {
    return Vec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline constexpr Vec3 operator*(const Vec3& a, const Vec3& b) {
    return Vec3(a.x * b.x, a.y * b.y, a.z * b.z);
}

inline constexpr Vec3 operator*(const Vec3& v, float t) {
    return Vec3(v.x * t, v.y * t, v.z * t);
}

inline constexpr Vec3 operator*(float t, const Vec3& v) {
    return v * t;
}

inline constexpr Vec3 operator/(const Vec3& v, float t) {
    return v * (1.0f / t);
}

inline constexpr float dot(const Vec3& a, const Vec3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline constexpr Vec3 cross(const Vec3& a, const Vec3& b) {
    return Vec3(
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    );
}

inline Vec3 normalize(const Vec3& v) {
    float len = v.length();
    return len > 0.0f ? v / len : Vec3(0.0f);
}

inline Vec3 min_vec(const Vec3& a, const Vec3& b) {
    return Vec3(std::min(a.x, b.x), std::min(a.y, b.y), std::min(a.z, b.z));
}

inline Vec3 max_vec(const Vec3& a, const Vec3& b) {
    return Vec3(std::max(a.x, b.x), std::max(a.y, b.y), std::max(a.z, b.z));
}

inline Vec3 reflect(const Vec3& v, const Vec3& n) {
    return v - 2.0f * dot(v, n) * n;
}

inline Vec3 refract(const Vec3& uv, const Vec3& n, float etai_over_etat) {
    float cos_theta = std::min(dot(-uv, n), 1.0f);
    Vec3 r_out_perp = etai_over_etat * (uv + cos_theta * n);
    Vec3 r_out_parallel = -std::sqrt(std::fabs(1.0f - r_out_perp.length_squared())) * n;
    return r_out_perp + r_out_parallel;
}

inline Vec3 lerp(const Vec3& a, const Vec3& b, float t) {
    return (1.0f - t) * a + t * b;
}

inline float clamp(float x, float lo, float hi) {
    return std::max(lo, std::min(hi, x));
}

} // namespace srt
