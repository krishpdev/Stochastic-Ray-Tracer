#include "render/image_io.hpp"
#include "math/vec3.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <vector>

namespace srt {

namespace {

Vec3 aces_filmic(const Vec3& x) {
    constexpr float a = 2.51f;
    constexpr float b = 0.03f;
    constexpr float c = 2.43f;
    constexpr float d = 0.59f;
    constexpr float e = 0.14f;
    auto map_ch = [&](float v) {
        return clamp((v * (a * v + b)) / (v * (c * v + d) + e), 0.0f, 1.0f);
    };
    return Vec3(map_ch(x.x), map_ch(x.y), map_ch(x.z));
}

uint8_t linear_to_srgb_u8(float v) {
    float gamma = std::pow(clamp(v, 0.0f, 1.0f), 1.0f / 2.2f);
    return static_cast<uint8_t>(clamp(gamma * 255.0f + 0.5f, 0.0f, 255.0f));
}

uint32_t crc32_update(uint32_t crc, const uint8_t* data, std::size_t len) {
    crc = ~crc;
    for (std::size_t i = 0; i < len; ++i) {
        crc ^= data[i];
        for (int k = 0; k < 8; ++k) {
            crc = (crc >> 1) ^ (0xEDB88320U & (-(crc & 1U)));
        }
    }
    return ~crc;
}

void write_be32(std::vector<uint8_t>& out, uint32_t val) {
    out.push_back(static_cast<uint8_t>((val >> 24) & 0xFF));
    out.push_back(static_cast<uint8_t>((val >> 16) & 0xFF));
    out.push_back(static_cast<uint8_t>((val >> 8) & 0xFF));
    out.push_back(static_cast<uint8_t>(val & 0xFF));
}

void write_png_chunk(std::vector<uint8_t>& out, const char type[4], const std::vector<uint8_t>& data) {
    write_be32(out, static_cast<uint32_t>(data.size()));
    std::size_t type_pos = out.size();
    out.push_back(static_cast<uint8_t>(type[0]));
    out.push_back(static_cast<uint8_t>(type[1]));
    out.push_back(static_cast<uint8_t>(type[2]));
    out.push_back(static_cast<uint8_t>(type[3]));
    out.insert(out.end(), data.begin(), data.end());
    uint32_t crc = crc32_update(0, out.data() + type_pos, 4 + data.size());
    write_be32(out, crc);
}

uint32_t adler32(const uint8_t* data, std::size_t len) {
    constexpr uint32_t kMod = 65521;
    uint32_t s1 = 1, s2 = 0;
    for (std::size_t i = 0; i < len; ++i) {
        s1 = (s1 + data[i]) % kMod;
        s2 = (s2 + s1) % kMod;
    }
    return (s2 << 16) | s1;
}

} // namespace

bool ImageIO::save_ppm(const std::string& path, int width, int height,
                       const std::vector<float>& linear_rgba, float exposure) {
    std::ofstream ofs(path, std::ios::binary);
    if (!ofs.is_open()) return false;

    ofs << "P6\n" << width << " " << height << "\n255\n";
    for (int y = height - 1; y >= 0; --y) {
        for (int x = 0; x < width; ++x) {
            std::size_t idx = (static_cast<std::size_t>(y) * width + x) * 4;
            Vec3 hdr(linear_rgba[idx], linear_rgba[idx + 1], linear_rgba[idx + 2]);
            Vec3 mapped = aces_filmic(hdr * exposure);
            uint8_t rgb[3] = {
                linear_to_srgb_u8(mapped.x),
                linear_to_srgb_u8(mapped.y),
                linear_to_srgb_u8(mapped.z)
            };
            ofs.write(reinterpret_cast<const char*>(rgb), 3);
        }
    }
    return ofs.good();
}

bool ImageIO::save_png(const std::string& path, int width, int height,
                       const std::vector<float>& linear_rgba, float exposure) {
    // Build raw filtered scanlines (filter type 0 = None, RGB 8-bit)
    std::size_t row_bytes = 1 + static_cast<std::size_t>(width) * 3;
    std::vector<uint8_t> raw(row_bytes * height);

    for (int row = 0; row < height; ++row) {
        int src_y = height - 1 - row;
        uint8_t* dst = raw.data() + static_cast<std::size_t>(row) * row_bytes;
        dst[0] = 0; // Filter: None
        for (int x = 0; x < width; ++x) {
            std::size_t idx = (static_cast<std::size_t>(src_y) * width + x) * 4;
            Vec3 hdr(linear_rgba[idx], linear_rgba[idx + 1], linear_rgba[idx + 2]);
            Vec3 mapped = aces_filmic(hdr * exposure);
            dst[1 + x * 3 + 0] = linear_to_srgb_u8(mapped.x);
            dst[1 + x * 3 + 1] = linear_to_srgb_u8(mapped.y);
            dst[1 + x * 3 + 2] = linear_to_srgb_u8(mapped.z);
        }
    }

    // Wrap raw scanlines in zlib stored-block format (RFC 1950 / 1951)
    std::vector<uint8_t> zlib_stream;
    zlib_stream.reserve(raw.size() + 64);
    zlib_stream.push_back(0x78); // CMF: deflate, 32K window
    zlib_stream.push_back(0x01); // FLG: no dict, fastest

    std::size_t offset = 0;
    while (offset < raw.size()) {
        std::size_t block_len = std::min<std::size_t>(65535, raw.size() - offset);
        bool is_last = (offset + block_len) >= raw.size();
        zlib_stream.push_back(is_last ? 0x01 : 0x00);
        uint16_t len16 = static_cast<uint16_t>(block_len);
        uint16_t nlen16 = static_cast<uint16_t>(~len16);
        zlib_stream.push_back(static_cast<uint8_t>(len16 & 0xFF));
        zlib_stream.push_back(static_cast<uint8_t>((len16 >> 8) & 0xFF));
        zlib_stream.push_back(static_cast<uint8_t>(nlen16 & 0xFF));
        zlib_stream.push_back(static_cast<uint8_t>((nlen16 >> 8) & 0xFF));
        zlib_stream.insert(zlib_stream.end(), raw.begin() + offset, raw.begin() + offset + block_len);
        offset += block_len;
    }
    write_be32(zlib_stream, adler32(raw.data(), raw.size()));

    std::vector<uint8_t> png;
    const uint8_t sig[8] = {137, 80, 78, 71, 13, 10, 26, 10};
    png.insert(png.end(), sig, sig + 8);

    std::vector<uint8_t> ihdr;
    write_be32(ihdr, static_cast<uint32_t>(width));
    write_be32(ihdr, static_cast<uint32_t>(height));
    ihdr.push_back(8); // bit depth
    ihdr.push_back(2); // color type: RGB
    ihdr.push_back(0); // compression
    ihdr.push_back(0); // filter
    ihdr.push_back(0); // interlace
    write_png_chunk(png, "IHDR", ihdr);
    write_png_chunk(png, "IDAT", zlib_stream);
    write_png_chunk(png, "IEND", {});

    std::ofstream ofs(path, std::ios::binary);
    if (!ofs.is_open()) return false;
    ofs.write(reinterpret_cast<const char*>(png.data()), static_cast<std::streamsize>(png.size()));
    return ofs.good();
}

} // namespace srt
