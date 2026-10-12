#pragma once

#include "geometry/triangle.hpp"
#include "math/onb.hpp"
#include "math/ray.hpp"
#include "math/rng.hpp"
#include "math/vec3.hpp"
#include <algorithm>
#include <cmath>

namespace srt {

enum class MaterialType {
    Lambertian,
    Metal,
    Dielectric,
    Plastic,
    DiffuseLight
};

struct Material {
    MaterialType type = MaterialType::Lambertian;
    Color albedo{0.8f, 0.8f, 0.8f};
    Color emission{0.0f, 0.0f, 0.0f};
    float roughness = 0.2f;
    float ior = 1.5f;

    static Material lambertian(const Color& color) {
        Material m;
        m.type = MaterialType::Lambertian;
        m.albedo = color;
        return m;
    }

    static Material metal(const Color& color, float rough) {
        Material m;
        m.type = MaterialType::Metal;
        m.albedo = color;
        m.roughness = clamp(rough, 0.0f, 1.0f);
        return m;
    }

    static Material dielectric(float index_of_refraction, const Color& tint = Color(1.0f)) {
        Material m;
        m.type = MaterialType::Dielectric;
        m.albedo = tint;
        m.ior = index_of_refraction;
        return m;
    }

    static Material plastic(const Color& color, float rough = 0.15f, float index_of_refraction = 1.5f) {
        Material m;
        m.type = MaterialType::Plastic;
        m.albedo = color;
        m.roughness = clamp(rough, 0.0f, 1.0f);
        m.ior = index_of_refraction;
        return m;
    }

    static Material emissive(const Color& emit_color) {
        Material m;
        m.type = MaterialType::DiffuseLight;
        m.emission = emit_color;
        return m;
    }

    static float schlick_reflectance(float cosine, float ref_idx) {
        float r0 = (1.0f - ref_idx) / (1.0f + ref_idx);
        r0 = r0 * r0;
        return r0 + (1.0f - r0) * std::pow(1.0f - cosine, 5.0f);
    }

    bool scatter(const Ray& r_in, const HitRecord& rec, RNG& rng,
                 Color& attenuation, Ray& scattered) const {
        switch (type) {
            case MaterialType::Lambertian: {
                ONB uvw;
                uvw.build_from_w(rec.normal);
                Vec3 dir = uvw.local(rng.cosine_hemisphere());
                if (dir.near_zero()) dir = rec.normal;
                scattered = Ray(rec.point + rec.normal * 1e-4f, normalize(dir));
                attenuation = albedo;
                return true;
            }
            case MaterialType::Metal: {
                Vec3 reflected = reflect(normalize(r_in.direction), rec.normal);
                Vec3 dir = normalize(reflected + roughness * rng.random_in_unit_sphere());
                scattered = Ray(rec.point + rec.normal * 1e-4f, dir);
                attenuation = albedo;
                return dot(scattered.direction, rec.normal) > 0.0f;
            }
            case MaterialType::Dielectric: {
                attenuation = albedo;
                float ratio = rec.front_face ? (1.0f / ior) : ior;
                Vec3 unit_dir = normalize(r_in.direction);
                float cos_theta = std::min(dot(-unit_dir, rec.normal), 1.0f);
                float sin_theta = std::sqrt(std::max(0.0f, 1.0f - cos_theta * cos_theta));

                bool cannot_refract = ratio * sin_theta > 1.0f;
                Vec3 dir;
                if (cannot_refract || schlick_reflectance(cos_theta, ratio) > rng.uniform_float()) {
                    dir = reflect(unit_dir, rec.normal);
                    scattered = Ray(rec.point + rec.normal * 1e-4f, normalize(dir));
                } else {
                    dir = refract(unit_dir, rec.normal, ratio);
                    scattered = Ray(rec.point - rec.normal * 1e-4f, normalize(dir));
                }
                return true;
            }
            case MaterialType::Plastic: {
                Vec3 unit_dir = normalize(r_in.direction);
                float cos_theta = std::min(dot(-unit_dir, rec.normal), 1.0f);
                float fresnel = schlick_reflectance(cos_theta, 1.0f / ior);
                if (rng.uniform_float() < fresnel) {
                    Vec3 reflected = reflect(unit_dir, rec.normal);
                    Vec3 dir = normalize(reflected + roughness * rng.random_in_unit_sphere());
                    scattered = Ray(rec.point + rec.normal * 1e-4f, dir);
                    attenuation = Color(1.0f, 1.0f, 1.0f);
                    return dot(scattered.direction, rec.normal) > 0.0f;
                } else {
                    ONB uvw;
                    uvw.build_from_w(rec.normal);
                    Vec3 dir = uvw.local(rng.cosine_hemisphere());
                    if (dir.near_zero()) dir = rec.normal;
                    scattered = Ray(rec.point + rec.normal * 1e-4f, normalize(dir));
                    attenuation = albedo;
                    return true;
                }
            }
            case MaterialType::DiffuseLight:
                return false;
        }
        return false;
    }
};

} // namespace srt
