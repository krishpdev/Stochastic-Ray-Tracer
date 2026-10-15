#pragma once

#include "geometry/bvh.hpp"
#include "geometry/triangle.hpp"
#include "math/ray.hpp"
#include "math/vec3.hpp"
#include "render/material.hpp"
#include <string>
#include <vector>

namespace srt {

class Scene {
public:
    int add_material(const Material& mat);
    void add_triangle(const Triangle& tri);
    void add_quad(const Vec3& p0, const Vec3& p1, const Vec3& p2, const Vec3& p3,
                  int material_id, bool flat_shaded = true);

    bool load_monkey_scene(const std::string& monkey_obj_path);
    void build_bvh();

    bool intersect(const Ray& r, float t_min, float t_max, HitRecord& rec) const;
    Color sky_color(const Ray& r) const;

    const Material& material(int id) const { return materials_[id]; }
    std::size_t triangle_count() const { return bvh_.empty() ? triangles_.size() : bvh_.triangle_count(); }

private:
    std::vector<Material> materials_;
    std::vector<Triangle> triangles_;
    BVH bvh_;

    Color sky_top_{0.18f, 0.24f, 0.36f};
    Color sky_bottom_{0.04f, 0.04f, 0.06f};
};

} // namespace srt
