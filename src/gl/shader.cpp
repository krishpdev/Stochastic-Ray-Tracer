#include "gl/shader.hpp"

#include <fstream>
#include <iostream>
#include <sstream>

namespace srt::gl {

namespace {

std::string read_text_file(const std::string& path) {
    std::ifstream ifs(path);
    if (!ifs.is_open()) return {};
    std::ostringstream oss;
    oss << ifs.rdbuf();
    return oss.str();
}

} // namespace

ShaderProgram::~ShaderProgram() {
    if (program_id_ != 0 && api().glDeleteProgram) {
        api().glDeleteProgram(program_id_);
        program_id_ = 0;
    }
}

GLuint ShaderProgram::compile_shader(GLenum type, const std::string& src) {
    auto& g = api();
    GLuint shader = g.glCreateShader(type);
    const char* cstr = src.c_str();
    g.glShaderSource(shader, 1, &cstr, nullptr);
    g.glCompileShader(shader);

    GLint ok = 0;
    g.glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[1024]{};
        g.glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
        std::cerr << "Shader compilation error:\n" << log << std::endl;
        g.glDeleteShader(shader);
        return 0;
    }
    return shader;
}

bool ShaderProgram::load_from_files(const std::string& vert_path, const std::string& frag_path) {
    std::string vert = read_text_file(vert_path);
    std::string frag = read_text_file(frag_path);
    if (vert.empty() || frag.empty()) {
        std::cerr << "Failed to read shader files: " << vert_path << ", " << frag_path << std::endl;
        return false;
    }
    return load_from_sources(vert, frag);
}

bool ShaderProgram::load_from_sources(const std::string& vert_src, const std::string& frag_src) {
    auto& g = api();
    GLuint vs = compile_shader(GL_VERTEX_SHADER, vert_src);
    if (!vs) return false;
    GLuint fs = compile_shader(GL_FRAGMENT_SHADER, frag_src);
    if (!fs) {
        g.glDeleteShader(vs);
        return false;
    }

    GLuint prog = g.glCreateProgram();
    g.glAttachShader(prog, vs);
    g.glAttachShader(prog, fs);
    g.glLinkProgram(prog);
    g.glDeleteShader(vs);
    g.glDeleteShader(fs);

    GLint linked = 0;
    g.glGetProgramiv(prog, GL_LINK_STATUS, &linked);
    if (!linked) {
        char log[1024]{};
        g.glGetProgramInfoLog(prog, sizeof(log), nullptr, log);
        std::cerr << "Program link error:\n" << log << std::endl;
        g.glDeleteProgram(prog);
        return false;
    }

    if (program_id_ != 0) {
        g.glDeleteProgram(program_id_);
    }
    program_id_ = prog;
    return true;
}

void ShaderProgram::use() const {
    if (program_id_ != 0) {
        api().glUseProgram(program_id_);
    }
}

void ShaderProgram::set_int(const char* name, int value) const {
    if (program_id_ != 0) {
        GLint loc = api().glGetUniformLocation(program_id_, name);
        if (loc >= 0) api().glUniform1i(loc, value);
    }
}

void ShaderProgram::set_float(const char* name, float value) const {
    if (program_id_ != 0) {
        GLint loc = api().glGetUniformLocation(program_id_, name);
        if (loc >= 0) api().glUniform1f(loc, value);
    }
}

} // namespace srt::gl
