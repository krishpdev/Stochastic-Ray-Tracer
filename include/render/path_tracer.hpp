#pragma once

#include "math/vec3.hpp"
#include "render/camera.hpp"
#include "render/scene.hpp"
#include <cstdint>
#include <vector>

namespace srt {

struct RenderConfig {
    int width = 800;
    int height = 600;
    int max_depth = 8;
    int num_threads = 0; // 0 = auto hardware concurrency
};

class PathTracer {
public:
    PathTracer(int width, int height, int max_depth = 8);

    void resize(int width, int height);
    void reset_accumulation();

    // Renders 1 stochastic sample per pixel and accumulates into the RGBA32F buffer.
    void render_sample_pass(const Scene& scene, const Camera& camera, int num_threads = 0);

    int width() const { return width_; }
    int height() const { return height_; }
    uint32_t sample_count() const { return sample_count_; }

    // Returns average linear RGB values in RGBA32F layout (alpha = 1.0f).
    const std::vector<float>& linear_rgba_buffer() const { return display_rgba_; }

private:
    Color trace_ray(const Scene& scene, const Ray& r, RNG& rng, int depth) const;

    int width_;
    int height_;
    int max_depth_;
    uint32_t sample_count_ = 0;

    std::vector<float> accum_rgb_;
    std::vector<float> display_rgba_;
};

} // namespace srt
