#pragma once

#include "geometry/triangle.hpp"
#include "math/vec3.hpp"
#include <string>
#include <unordered_map>
#include <vector>

namespace srt {

struct ObjLoadOptions {
    Vec3 translation{0.0f, 0.0f, 0.0f};
    float scale = 1.0f;
    bool flat_shaded = true;
    int default_material_id = 0;
    std::unordered_map<std::string, int> material_map;
};

class ObjLoader {
public:
    static bool load(const std::string& path,
                     std::vector<Triangle>& out_triangles,
                     const ObjLoadOptions& options = {});
};

} // namespace srt
