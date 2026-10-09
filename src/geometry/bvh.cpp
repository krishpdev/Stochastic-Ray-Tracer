#include "geometry/bvh.hpp"

#include <algorithm>
#include <array>

namespace srt {

void BVH::build(std::vector<Triangle> triangles) {
    triangles_ = std::move(triangles);
    nodes_.clear();
    if (triangles_.empty()) return;

    nodes_.reserve(triangles_.size() * 2);
    build_recursive(0, static_cast<uint32_t>(triangles_.size()));
}

uint32_t BVH::build_recursive(uint32_t start, uint32_t end) {
    uint32_t node_idx = static_cast<uint32_t>(nodes_.size());
    nodes_.emplace_back();

    AABB node_box;
    AABB centroid_box;
    for (uint32_t i = start; i < end; ++i) {
        node_box.expand(triangles_[i].bounding_box());
        centroid_box.expand(triangles_[i].centroid());
    }

    uint32_t count = end - start;
    if (count <= 4) {
        nodes_[node_idx].box = node_box;
        nodes_[node_idx].left_or_first = start;
        nodes_[node_idx].right_or_count = count;
        nodes_[node_idx].is_leaf = true;
        return node_idx;
    }

    int axis = centroid_box.longest_axis();
    uint32_t mid = start + count / 2;

    std::nth_element(
        triangles_.begin() + start,
        triangles_.begin() + mid,
        triangles_.begin() + end,
        [axis](const Triangle& a, const Triangle& b) {
            return a.centroid()[axis] < b.centroid()[axis];
        }
    );

    uint32_t left_idx = build_recursive(start, mid);
    uint32_t right_idx = build_recursive(mid, end);

    nodes_[node_idx].box = node_box;
    nodes_[node_idx].left_or_first = left_idx;
    nodes_[node_idx].right_or_count = right_idx;
    nodes_[node_idx].is_leaf = false;
    return node_idx;
}

bool BVH::intersect(const Ray& r, float t_min, float t_max, HitRecord& rec) const {
    if (nodes_.empty()) return false;

    std::array<uint32_t, 64> stack{};
    int sp = 0;
    stack[sp++] = 0;

    bool hit_anything = false;
    float closest = t_max;

    while (sp > 0) {
        uint32_t idx = stack[--sp];
        const BVHNode& node = nodes_[idx];

        if (!node.box.hit(r, t_min, closest)) {
            continue;
        }

        if (node.is_leaf) {
            for (uint32_t i = 0; i < node.right_or_count; ++i) {
                HitRecord temp;
                if (triangles_[node.left_or_first + i].intersect(r, t_min, closest, temp)) {
                    hit_anything = true;
                    closest = temp.t;
                    rec = temp;
                }
            }
        } else {
            if (sp + 2 <= static_cast<int>(stack.size())) {
                stack[sp++] = node.left_or_first;
                stack[sp++] = node.right_or_count;
            }
        }
    }

    return hit_anything;
}

} // namespace srt
