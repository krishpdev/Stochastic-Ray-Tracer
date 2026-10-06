#pragma once

#include "geometry/aabb.hpp"
#include "math/ray.hpp"
#include "math/vec3.hpp"
#include <cmath>

namespace srt {

struct HitRecord {
    Vec3 point;
    Vec3 normal;
    float t = 0.0f;
    bool front_face = true;
    int material_id = 0;

    void set_face_normal(const Ray& r, const Vec3& outward_normal) {
        front_face = dot(r.direction, outward_normal) < 0.0f;
        normal = front_face ? outward_normal : -outward_normal;
    }
};

struct Triangle {
    Vec3 v0, v1, v2;
    Vec3 n0, n1, n2;
    Vec3 face_normal;
    int material_id = 0;
    bool flat_shaded = true;

    Triangle() = default;

    Triangle(const Vec3& a, const Vec3& b, const Vec3& c, int mat_id = 0, bool flat = true)
        : v0(a), v1(b), v2(c), material_id(mat_id), flat_shaded(flat) {
        face_normal = normalize(cross(v1 - v0, v2 - v0));
        n0 = n1 = n2 = face_normal;
    }

    AABB bounding_box() const {
        AABB box;
        box.expand(v0);
        box.expand(v1);
        box.expand(v2);
        // Pad slightly to avoid zero-thickness AABBs on axis-aligned triangles.
        constexpr float kEps = 1e-4f;
        box.min -= Vec3(kEps);
        box.max += Vec3(kEps);
        return box;
    }

    Vec3 centroid() const {
        return (v0 + v1 + v2) * (1.0f / 3.0f);
    }

    bool intersect(const Ray& r, float t_min, float t_max, HitRecord& rec) const {
        constexpr float kEps = 1e-7f;
        Vec3 e1 = v1 - v0;
        Vec3 e2 = v2 - v0;
        Vec3 pvec = cross(r.direction, e2);
        float det = dot(e1, pvec);

        if (std::fabs(det) < kEps) return false;
        float inv_det = 1.0f / det;

        Vec3 tvec = r.origin - v0;
        float u = dot(tvec, pvec) * inv_det;
        if (u < 0.0f || u > 1.0f) return false;

        Vec3 qvec = cross(tvec, e1);
        float v = dot(r.direction, qvec) * inv_det;
        if (v < 0.0f || u + v > 1.0f) return false;

        float t = dot(e2, qvec) * inv_det;
        if (t < t_min || t > t_max) return false;

        rec.t = t;
        rec.point = r.at(t);
        rec.material_id = material_id;

        Vec3 outward = flat_shaded
            ? face_normal
            : normalize((1.0f - u - v) * n0 + u * n1 + v * n2);
        rec.set_face_normal(r, outward);
        return true;
    }
};

} // namespace srt
