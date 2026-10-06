#include "geometry/obj_loader.hpp"

#include <cstdlib>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace srt {

namespace {

int resolve_index(int raw_idx, std::size_t count) {
    if (raw_idx > 0) return raw_idx - 1;
    if (raw_idx < 0) return static_cast<int>(count) + raw_idx;
    return -1;
}

struct FaceVertex {
    int v = -1;
    int vn = -1;
};

FaceVertex parse_face_token(const std::string& token,
                            std::size_t v_count,
                            std::size_t vn_count) {
    FaceVertex fv;
    std::size_t first_slash = token.find('/');
    if (first_slash == std::string::npos) {
        fv.v = resolve_index(std::atoi(token.c_str()), v_count);
        return fv;
    }

    fv.v = resolve_index(std::atoi(token.substr(0, first_slash).c_str()), v_count);
    std::size_t second_slash = token.find('/', first_slash + 1);
    if (second_slash != std::string::npos && second_slash + 1 < token.size()) {
        fv.vn = resolve_index(std::atoi(token.substr(second_slash + 1).c_str()), vn_count);
    }
    return fv;
}

} // namespace

bool ObjLoader::load(const std::string& path,
                     std::vector<Triangle>& out_triangles,
                     const ObjLoadOptions& options) {
    std::ifstream file(path);
    if (!file.is_open()) {
        return false;
    }

    std::vector<Vec3> positions;
    std::vector<Vec3> normals;
    int current_material = options.default_material_id;

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;

        std::istringstream iss(line);
        std::string prefix;
        iss >> prefix;

        if (prefix == "v") {
            float x = 0.0f, y = 0.0f, z = 0.0f;
            if (iss >> x >> y >> z) {
                positions.push_back(Vec3(x, y, z) * options.scale + options.translation);
            }
        } else if (prefix == "vn") {
            float x = 0.0f, y = 0.0f, z = 0.0f;
            if (iss >> x >> y >> z) {
                normals.push_back(normalize(Vec3(x, y, z)));
            }
        } else if (prefix == "usemtl") {
            std::string mat_name;
            if (iss >> mat_name) {
                auto it = options.material_map.find(mat_name);
                current_material = (it != options.material_map.end())
                    ? it->second
                    : options.default_material_id;
            }
        } else if (prefix == "f") {
            std::vector<FaceVertex> verts;
            std::string tok;
            while (iss >> tok) {
                FaceVertex fv = parse_face_token(tok, positions.size(), normals.size());
                if (fv.v >= 0 && static_cast<std::size_t>(fv.v) < positions.size()) {
                    verts.push_back(fv);
                }
            }

            if (verts.size() < 3) continue;

            for (std::size_t i = 1; i + 1 < verts.size(); ++i) {
                const Vec3& p0 = positions[verts[0].v];
                const Vec3& p1 = positions[verts[i].v];
                const Vec3& p2 = positions[verts[i + 1].v];

                // Skip degenerate zero-area triangles.
                if (cross(p1 - p0, p2 - p0).length_squared() < 1e-12f) continue;

                Triangle tri(p0, p1, p2, current_material, options.flat_shaded);
                if (!options.flat_shaded &&
                    verts[0].vn >= 0 && verts[i].vn >= 0 && verts[i + 1].vn >= 0) {
                    tri.n0 = normals[verts[0].vn];
                    tri.n1 = normals[verts[i].vn];
                    tri.n2 = normals[verts[i + 1].vn];
                }
                out_triangles.push_back(tri);
            }
        }
    }

    return !out_triangles.empty();
}

} // namespace srt
