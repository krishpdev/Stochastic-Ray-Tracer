#include "gl/gl_viewer.hpp"
#include "render/camera.hpp"
#include "render/image_io.hpp"
#include "render/path_tracer.hpp"
#include "render/scene.hpp"

#include <chrono>
#include <cstdlib>
#include <iostream>
#include <string>

namespace {

struct CliOptions {
    int width = 800;
    int height = 600;
    int samples = 128;
    int max_depth = 8;
    bool headless = false;
    std::string scene_path = "assets/monkey.obj";
    std::string shader_dir = "shaders";
    std::string output_path = "renders/monkey_face.png";
};

bool ends_with(const std::string& s, const std::string& suffix) {
    return s.size() >= suffix.size() &&
           s.compare(s.size() - suffix.size(), suffix.size(), suffix) == 0;
}

CliOptions parse_args(int argc, char** argv) {
    CliOptions opts;
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--headless") {
            opts.headless = true;
        } else if (arg == "--width" && i + 1 < argc) {
            opts.width = std::atoi(argv[++i]);
        } else if (arg == "--height" && i + 1 < argc) {
            opts.height = std::atoi(argv[++i]);
        } else if (arg == "--samples" && i + 1 < argc) {
            opts.samples = std::atoi(argv[++i]);
        } else if (arg == "--depth" && i + 1 < argc) {
            opts.max_depth = std::atoi(argv[++i]);
        } else if (arg == "--scene" && i + 1 < argc) {
            opts.scene_path = argv[++i];
        } else if (arg == "--shaders" && i + 1 < argc) {
            opts.shader_dir = argv[++i];
        } else if (arg == "--output" && i + 1 < argc) {
            opts.output_path = argv[++i];
        } else if (arg == "--help" || arg == "-h") {
            std::cout << "Usage: stochastic_raytracer [options]\n"
                      << "  --headless          Run without OpenGL window and write output image\n"
                      << "  --width <px>        Image width (default: 800)\n"
                      << "  --height <px>       Image height (default: 600)\n"
                      << "  --samples <n>       Samples per pixel (default: 128)\n"
                      << "  --depth <n>         Max ray bounce depth (default: 8)\n"
                      << "  --scene <path>      OBJ mesh path (default: assets/monkey.obj)\n"
                      << "  --shaders <dir>     GLSL shader directory (default: shaders)\n"
                      << "  --output <path>     Output image (.png or .ppm)\n";
            std::exit(0);
        }
    }
    return opts;
}

} // namespace

int main(int argc, char** argv) {
    CliOptions opts = parse_args(argc, argv);

    srt::Scene scene;
    if (!scene.load_monkey_scene(opts.scene_path)) {
        std::cerr << "Error: failed to load scene mesh from '" << opts.scene_path << "'" << std::endl;
        return 1;
    }

    std::cout << "Loaded scene with " << scene.triangle_count() << " triangles." << std::endl;

    float aspect = static_cast<float>(opts.width) / static_cast<float>(opts.height);
    srt::Vec3 look_from(0.55f, 0.35f, 2.85f);
    srt::Vec3 look_at(0.0f, 0.05f, 0.15f);
    srt::Camera camera(look_from, look_at, srt::Vec3(0.0f, 1.0f, 0.0f),
                       38.0f, aspect, 0.025f, (look_from - look_at).length());

    srt::PathTracer tracer(opts.width, opts.height, opts.max_depth);

    if (!opts.headless) {
        srt::gl::GLViewer viewer(opts.width, opts.height);
        if (viewer.run_interactive(scene, camera, tracer, static_cast<uint32_t>(opts.samples), opts.shader_dir)) {
            return 0;
        }
        std::cout << "Falling back to headless render..." << std::endl;
    }

    auto t0 = std::chrono::steady_clock::now();
    for (int s = 0; s < opts.samples; ++s) {
        tracer.render_sample_pass(scene, camera);
        if ((s + 1) % 16 == 0 || s + 1 == opts.samples) {
            std::cout << "\rRendering: " << (s + 1) << "/" << opts.samples << " spp" << std::flush;
        }
    }
    std::cout << std::endl;
    auto t1 = std::chrono::steady_clock::now();
    double elapsed = std::chrono::duration<double>(t1 - t0).count();
    std::cout << "Render finished in " << elapsed << " s." << std::endl;

    bool saved = ends_with(opts.output_path, ".ppm")
        ? srt::ImageIO::save_ppm(opts.output_path, opts.width, opts.height, tracer.linear_rgba_buffer())
        : srt::ImageIO::save_png(opts.output_path, opts.width, opts.height, tracer.linear_rgba_buffer());

    if (!saved) {
        std::cerr << "Error: failed to write output image to '" << opts.output_path << "'" << std::endl;
        return 1;
    }

    std::cout << "Saved render to " << opts.output_path << std::endl;
    return 0;
}
