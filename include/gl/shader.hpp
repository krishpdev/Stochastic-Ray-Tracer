#pragma once

#include "gl/gl_api.hpp"
#include <string>

namespace srt::gl {

class ShaderProgram {
public:
    ShaderProgram() = default;
    ~ShaderProgram();

    ShaderProgram(const ShaderProgram&) = delete;
    ShaderProgram& operator=(const ShaderProgram&) = delete;

    bool load_from_files(const std::string& vert_path, const std::string& frag_path);
    bool load_from_sources(const std::string& vert_src, const std::string& frag_src);

    void use() const;
    void set_int(const char* name, int value) const;
    void set_float(const char* name, float value) const;

    GLuint id() const { return program_id_; }

private:
    GLuint compile_shader(GLenum type, const std::string& src);
    GLuint program_id_ = 0;
};

} // namespace srt::gl
