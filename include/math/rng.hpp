#pragma once

#include "math/vec3.hpp"
#include <cmath>
#include <cstdint>

namespace srt {

class RNG {
public:
    explicit RNG(uint64_t seed = 0x853c49e6748fea9bULL) : state_(seed | 1ULL) {}

    uint32_t next_u32() {
        uint64_t old = state_;
        state_ = old * 6364136223846793005ULL + 1442695040888963407ULL;
        uint32_t xorshifted = static_cast<uint32_t>(((old >> 18u) ^ old) >> 27u);
        uint32_t rot = static_cast<uint32_t>(old >> 59u);
        return (xorshifted >> rot) | (xorshifted << ((-rot) & 31));
    }

    // Returns a float in [0, 1).
    float uniform_float() {
        return static_cast<float>(next_u32() >> 8) * (1.0f / 16777216.0f);
    }

    float uniform_float(float min_val, float max_val) {
        return min_val + (max_val - min_val) * uniform_float();
    }

    Vec3 random_in_unit_sphere() {
        while (true) {
            Vec3 p(uniform_float(-1.0f, 1.0f),
                   uniform_float(-1.0f, 1.0f),
                   uniform_float(-1.0f, 1.0f));
            if (p.length_squared() < 1.0f) return p;
        }
    }

    Vec3 random_unit_vector() {
        return normalize(random_in_unit_sphere());
    }

    Vec3 random_in_unit_disk() {
        while (true) {
            Vec3 p(uniform_float(-1.0f, 1.0f), uniform_float(-1.0f, 1.0f), 0.0f);
            if (p.length_squared() < 1.0f) return p;
        }
    }

    Vec3 cosine_hemisphere() {
        constexpr float kPi = 3.14159265358979323846f;
        float r1 = uniform_float();
        float r2 = uniform_float();
        float phi = 2.0f * kPi * r1;
        float r = std::sqrt(r2);
        float x = std::cos(phi) * r;
        float y = std::sin(phi) * r;
        float z = std::sqrt(std::max(0.0f, 1.0f - r2));
        return Vec3(x, y, z);
    }

private:
    uint64_t state_;
};

} // namespace srt
