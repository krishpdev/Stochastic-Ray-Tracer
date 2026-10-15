#include "render/path_tracer.hpp"
#include "math/rng.hpp"

#include <algorithm>
#include <atomic>
#include <limits>
#include <thread>

namespace srt {

namespace {

uint64_t hash_seed(uint32_t x, uint32_t y, uint32_t sample) {
    uint64_t h = (static_cast<uint64_t>(x) * 73856093ULL) ^
                 (static_cast<uint64_t>(y) * 19349663ULL) ^
                 (static_cast<uint64_t>(sample) * 83492791ULL);
    h ^= h >> 33;
    h *= 0xff51afd7ed558ccdULL;
    h ^= h >> 33;
    h *= 0xc4ceb9fe1a85ec53ULL;
    h ^= h >> 33;
    return h | 1ULL;
}

} // namespace

PathTracer::PathTracer(int width, int height, int max_depth)
    : width_(width), height_(height), max_depth_(max_depth) {
    resize(width, height);
}

void PathTracer::resize(int width, int height) {
    width_ = std::max(1, width);
    height_ = std::max(1, height);
    accum_rgb_.assign(static_cast<std::size_t>(width_) * height_ * 3, 0.0f);
    display_rgba_.assign(static_cast<std::size_t>(width_) * height_ * 4, 0.0f);
    sample_count_ = 0;
}

void PathTracer::reset_accumulation() {
    std::fill(accum_rgb_.begin(), accum_rgb_.end(), 0.0f);
    std::fill(display_rgba_.begin(), display_rgba_.end(), 0.0f);
    sample_count_ = 0;
}

Color PathTracer::trace_ray(const Scene& scene, const Ray& r, RNG& rng, int depth) const {
    Ray current_ray = r;
    Color throughput(1.0f, 1.0f, 1.0f);
    Color radiance(0.0f, 0.0f, 0.0f);

    for (int bounce = 0; bounce < depth; ++bounce) {
        HitRecord rec;
        if (!scene.intersect(current_ray, 1e-4f, std::numeric_limits<float>::infinity(), rec)) {
            radiance += throughput * scene.sky_color(current_ray);
            break;
        }

        const Material& mat = scene.material(rec.material_id);
        radiance += throughput * mat.emission;

        Color attenuation;
        Ray scattered;
        if (!mat.scatter(current_ray, rec, rng, attenuation, scattered)) {
            break;
        }

        throughput *= attenuation;

        // Russian roulette path termination after initial bounces.
        if (bounce >= 3) {
            float p = clamp(std::max({throughput.x, throughput.y, throughput.z}), 0.05f, 0.95f);
            if (rng.uniform_float() > p) {
                break;
            }
            throughput /= p;
        }

        current_ray = scattered;
    }

    // Clamp extreme fireflies for cleaner progressive convergence.
    constexpr float kMaxRadiance = 12.0f;
    radiance.x = std::min(radiance.x, kMaxRadiance);
    radiance.y = std::min(radiance.y, kMaxRadiance);
    radiance.z = std::min(radiance.z, kMaxRadiance);
    return radiance;
}

void PathTracer::render_sample_pass(const Scene& scene, const Camera& camera, int num_threads) {
    if (num_threads <= 0) {
        unsigned int hc = std::thread::hardware_concurrency();
        num_threads = hc > 0 ? static_cast<int>(hc) : 4;
    }
    num_threads = std::min(num_threads, height_);

    const uint32_t current_sample = sample_count_;
    const float inv_samples = 1.0f / static_cast<float>(current_sample + 1);
    std::atomic<int> next_row{0};

    auto worker = [&]() {
        while (true) {
            int y = next_row.fetch_add(1, std::memory_order_relaxed);
            if (y >= height_) break;

            for (int x = 0; x < width_; ++x) {
                RNG rng(hash_seed(static_cast<uint32_t>(x), static_cast<uint32_t>(y), current_sample));
                float u = (static_cast<float>(x) + rng.uniform_float()) / static_cast<float>(width_);
                float v = (static_cast<float>(y) + rng.uniform_float()) / static_cast<float>(height_);

                Ray ray = camera.get_ray(u, v, rng);
                Color sample_col = trace_ray(scene, ray, rng, max_depth_);

                std::size_t idx3 = (static_cast<std::size_t>(y) * width_ + x) * 3;
                accum_rgb_[idx3 + 0] += sample_col.x;
                accum_rgb_[idx3 + 1] += sample_col.y;
                accum_rgb_[idx3 + 2] += sample_col.z;

                std::size_t idx4 = (static_cast<std::size_t>(y) * width_ + x) * 4;
                display_rgba_[idx4 + 0] = accum_rgb_[idx3 + 0] * inv_samples;
                display_rgba_[idx4 + 1] = accum_rgb_[idx3 + 1] * inv_samples;
                display_rgba_[idx4 + 2] = accum_rgb_[idx3 + 2] * inv_samples;
                display_rgba_[idx4 + 3] = 1.0f;
            }
        }
    };

    std::vector<std::thread> threads;
    threads.reserve(static_cast<std::size_t>(num_threads));
    for (int i = 0; i < num_threads; ++i) {
        threads.emplace_back(worker);
    }
    for (auto& t : threads) {
        t.join();
    }

    ++sample_count_;
}

} // namespace srt
