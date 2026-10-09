#pragma once

#include "geometry/aabb.hpp"
#include "geometry/triangle.hpp"
#include "math/ray.hpp"
#include <cstdint>
#include <vector>

namespace srt {

struct BVHNode {
    AABB box;
    uint32_t left_or_first = 0;
    uint32_t right_or_count = 0;
    bool is_leaf = false;
};

class BVH {
public:
    void build(std::vector<Triangle> triangles);
    bool intersect(const Ray& r, float t_min, float t_max, HitRecord& rec) const;

    bool empty() const { return nodes_.empty(); }
    std::size_t triangle_count() const { return triangles_.size(); }
    std::size_t node_count() const { return nodes_.size(); }

private:
    uint32_t build_recursive(uint32_t start, uint32_t end);

    std::vector<Triangle> triangles_;
    std::vector<BVHNode> nodes_;
};

} // namespace srt
