#include "render/scene.hpp"
#include "geometry/obj_loader.hpp"
#include <algorithm>
#include <unordered_map>

namespace srt {

int Scene::add_material(const Material& mat) {
    materials_.push_back(mat);
    return static_cast<int>(materials_.size() - 1);
}

void Scene::add_triangle(const Triangle& tri) {
    triangles_.push_back(tri);
}

void Scene::add_quad(const Vec3& p0, const Vec3& p1, const Vec3& p2, const Vec3& p3,
                     int material_id, bool flat_shaded) {
    triangles_.emplace_back(p0, p1, p2, material_id, flat_shaded);
    triangles_.emplace_back(p0, p2, p3, material_id, flat_shaded);
}

bool Scene::intersect(const Ray& r, float t_min, float t_max, HitRecord& rec) const {
    return bvh_.intersect(r, t_min, t_max, rec);
}

Color Scene::sky_color(const Ray& r) const {
    Vec3 unit_dir = normalize(r.direction);
    float t = 0.5f * (unit_dir.y + 1.0f);
    return lerp(sky_bottom_, sky_top_, t);
}

void Scene::build_bvh() {
    bvh_.build(std::move(triangles_));
}

bool Scene::load_monkey_scene(const std::string& monkey_obj_path) {
    materials_.clear();
    triangles_.clear();

    // Monkey materials
    int mat_fur = add_material(Material::plastic(Color(0.55f, 0.33f, 0.18f), 0.38f, 1.45f));
    int mat_muzzle = add_material(Material::plastic(Color(0.84f, 0.64f, 0.46f), 0.45f, 1.42f));
    int mat_eye = add_material(Material::plastic(Color(0.05f, 0.05f, 0.06f), 0.04f, 1.6f));
    int mat_nostril = add_material(Material::lambertian(Color(0.18f, 0.10f, 0.07f)));

    // Studio environment materials
    int mat_floor = add_material(Material::plastic(Color(0.75f, 0.76f, 0.78f), 0.25f, 1.45f));
    int mat_backdrop = add_material(Material::lambertian(Color(0.22f, 0.25f, 0.32f)));
    int mat_pedestal = add_material(Material::metal(Color(0.82f, 0.76f, 0.66f), 0.22f));

    // Area lights (warm key light + cool fill/rim light)
    int mat_key_light = add_material(Material::emissive(Color(11.0f, 9.8f, 8.2f)));
    int mat_fill_light = add_material(Material::emissive(Color(3.6f, 4.6f, 6.4f)));
    int mat_rim_light = add_material(Material::emissive(Color(5.5f, 4.5f, 3.8f)));

    ObjLoadOptions opts;
    opts.scale = 1.0f;
    opts.translation = Vec3(0.0f, 0.15f, 0.0f);
    opts.flat_shaded = true;
    opts.default_material_id = mat_fur;
    opts.material_map = {
        {"Fur", mat_fur},
        {"Muzzle", mat_muzzle},
        {"Eye", mat_eye},
        {"Nostril", mat_nostril}
    };

    if (!ObjLoader::load(monkey_obj_path, triangles_, opts)) {
        return false;
    }

    // Studio floor at y = -1.05
    add_quad(Vec3(-7.0f, -1.05f, -7.0f),
             Vec3( 7.0f, -1.05f, -7.0f),
             Vec3( 7.0f, -1.05f,  7.0f),
             Vec3(-7.0f, -1.05f,  7.0f),
             mat_floor);

    // Subtle low-poly octagonal pedestal under the monkey bust
    add_quad(Vec3(-0.75f, -1.045f, -0.75f),
             Vec3( 0.75f, -1.045f, -0.75f),
             Vec3( 0.75f, -1.045f,  0.75f),
             Vec3(-0.75f, -1.045f,  0.75f),
             mat_pedestal);

    // Curved-feel studio backdrop wall behind the monkey
    add_quad(Vec3(-7.0f, -1.05f, -3.2f),
             Vec3( 7.0f, -1.05f, -3.2f),
             Vec3( 7.0f,  5.5f,  -3.2f),
             Vec3(-7.0f,  5.5f,  -3.2f),
             mat_backdrop);

    // Key area light (upper front-right)
    add_quad(Vec3(1.6f, 2.8f, 1.8f),
             Vec3(3.4f, 2.8f, 1.8f),
             Vec3(3.4f, 3.6f, 0.2f),
             Vec3(1.6f, 3.6f, 0.2f),
             mat_key_light);

    // Cool fill area light (left side)
    add_quad(Vec3(-3.6f, 0.6f, 1.2f),
             Vec3(-3.6f, 0.6f, 2.8f),
             Vec3(-3.6f, 2.5f, 2.8f),
             Vec3(-3.6f, 2.5f, 1.2f),
             mat_fill_light);

    // Warm rim light (behind-top)
    add_quad(Vec3(-1.4f, 2.4f, -2.0f),
             Vec3( 1.4f, 2.4f, -2.0f),
             Vec3( 1.4f, 3.1f, -1.4f),
             Vec3(-1.4f, 3.1f, -1.4f),
             mat_rim_light);

    build_bvh();
    return true;
}

} // namespace srt
