#include "geometry/bvh.hpp"
#include "geometry/obj_loader.hpp"
#include "geometry/triangle.hpp"
#include "math/onb.hpp"
#include "math/rng.hpp"
#include "math/vec3.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <vector>

#define CHECK(cond)                                                               \
    do {                                                                          \
        if (!(cond)) {                                                            \
            std::cerr << "Test failed: " << #cond << " at line " << __LINE__      \
                      << std::endl;                                               \
            std::exit(1);                                                         \
        }                                                                         \
    } while (0)

namespace {

void test_vec3_and_onb() {
    srt::Vec3 a(1.0f, 2.0f, 3.0f);
    srt::Vec3 b(4.0f, -5.0f, 6.0f);
    CHECK(std::fabs(srt::dot(a, b) - 12.0f) < 1e-5f);

    srt::Vec3 c = srt::cross(srt::Vec3(1, 0, 0), srt::Vec3(0, 1, 0));
    CHECK((c - srt::Vec3(0, 0, 1)).length() < 1e-5f);

    srt::ONB onb;
    onb.build_from_w(srt::Vec3(0.3f, 0.7f, -0.2f));
    CHECK(std::fabs(srt::dot(onb.u, onb.v)) < 1e-5f);
    CHECK(std::fabs(srt::dot(onb.u, onb.w)) < 1e-5f);
    CHECK(std::fabs(srt::dot(onb.v, onb.w)) < 1e-5f);
}

void test_triangle_and_bvh() {
    std::vector<srt::Triangle> tris;
    tris.emplace_back(srt::Vec3(-1, -1, 0), srt::Vec3(1, -1, 0), srt::Vec3(0, 1, 0), 0);
    tris.emplace_back(srt::Vec3(-1, -1, -2), srt::Vec3(1, -1, -2), srt::Vec3(0, 1, -2), 1);

    srt::BVH bvh;
    bvh.build(tris);

    srt::Ray ray(srt::Vec3(0, 0, 3), srt::Vec3(0, 0, -1));
    srt::HitRecord rec;
    bool hit = bvh.intersect(ray, 1e-4f, 100.0f, rec);
    CHECK(hit);
    CHECK(rec.material_id == 0);
    CHECK(std::fabs(rec.t - 3.0f) < 1e-4f);

    srt::Ray miss_ray(srt::Vec3(5, 5, 3), srt::Vec3(0, 0, -1));
    CHECK(!bvh.intersect(miss_ray, 1e-4f, 100.0f, rec));
}

void test_monkey_obj_load() {
    std::vector<srt::Triangle> tris;
    srt::ObjLoadOptions opts;
    opts.material_map = {{"Fur", 0}, {"Muzzle", 1}, {"Eye", 2}, {"Nostril", 3}};
    bool loaded = srt::ObjLoader::load("../assets/monkey.obj", tris, opts);
    if (!loaded) {
        loaded = srt::ObjLoader::load("assets/monkey.obj", tris, opts);
    }
    CHECK(loaded);
    CHECK(tris.size() > 200);

    srt::BVH bvh;
    bvh.build(tris);
    srt::Ray front_ray(srt::Vec3(0, 0, 5), srt::Vec3(0, 0, -1));
    srt::HitRecord rec;
    CHECK(bvh.intersect(front_ray, 1e-4f, 100.0f, rec));
}

} // namespace

int main() {
    test_vec3_and_onb();
    test_triangle_and_bvh();
    test_monkey_obj_load();
    std::cout << "All core tests passed!" << std::endl;
    return 0;
}
