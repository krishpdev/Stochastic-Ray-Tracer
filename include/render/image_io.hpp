#pragma once

#include <string>
#include <vector>

namespace srt {

class ImageIO {
public:
    // Writes an RGBA32F linear framebuffer (bottom-up row order) to PPM or PNG.
    static bool save_ppm(const std::string& path, int width, int height,
                         const std::vector<float>& linear_rgba, float exposure = 1.0f);

    static bool save_png(const std::string& path, int width, int height,
                         const std::vector<float>& linear_rgba, float exposure = 1.0f);
};

} // namespace srt
