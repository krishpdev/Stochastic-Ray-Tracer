#pragma once

#include <cstddef>
#include <cstdint>

namespace srt::gl {

using GLenum = unsigned int;
using GLboolean = unsigned char;
using GLbitfield = unsigned int;
using GLint = int;
using GLuint = unsigned int;
using GLsizei = int;
using GLfloat = float;
using GLchar = char;
using GLsizeiptr = std::ptrdiff_t;

constexpr GLenum GL_FALSE = 0;
constexpr GLenum GL_TRUE = 1;
constexpr GLenum GL_TRIANGLES = 0x0004;
constexpr GLenum GL_TEXTURE_2D = 0x0DE1;
constexpr GLenum GL_TEXTURE_MAG_FILTER = 0x2800;
constexpr GLenum GL_TEXTURE_MIN_FILTER = 0x2801;
constexpr GLenum GL_TEXTURE_WRAP_S = 0x2802;
constexpr GLenum GL_TEXTURE_WRAP_T = 0x2803;
constexpr GLenum GL_LINEAR = 0x2601;
constexpr GLenum GL_CLAMP_TO_EDGE = 0x812F;
constexpr GLenum GL_RGBA = 0x1908;
constexpr GLenum GL_RGBA32F = 0x8814;
constexpr GLenum GL_FLOAT = 0x1406;
constexpr GLenum GL_UNSIGNED_BYTE = 0x1401;
constexpr GLenum GL_COLOR_BUFFER_BIT = 0x00004000;
constexpr GLenum GL_TEXTURE0 = 0x84C0;
constexpr GLenum GL_FRAGMENT_SHADER = 0x8B30;
constexpr GLenum GL_VERTEX_SHADER = 0x8B31;
constexpr GLenum GL_COMPILE_STATUS = 0x8B81;
constexpr GLenum GL_LINK_STATUS = 0x8B82;
constexpr GLenum GL_ARRAY_BUFFER = 0x8892;
constexpr GLenum GL_STATIC_DRAW = 0x88E4;

using GetProcFn = void* (*)(const char*);

struct Functions {
    void (*glClearColor)(GLfloat r, GLfloat g, GLfloat b, GLfloat a) = nullptr;
    void (*glClear)(GLbitfield mask) = nullptr;
    void (*glViewport)(GLint x, GLint y, GLsizei w, GLsizei h) = nullptr;
    void (*glGenVertexArrays)(GLsizei n, GLuint* arrays) = nullptr;
    void (*glDeleteVertexArrays)(GLsizei n, const GLuint* arrays) = nullptr;
    void (*glBindVertexArray)(GLuint array) = nullptr;
    void (*glGenBuffers)(GLsizei n, GLuint* buffers) = nullptr;
    void (*glDeleteBuffers)(GLsizei n, const GLuint* buffers) = nullptr;
    void (*glBindBuffer)(GLenum target, GLuint buffer) = nullptr;
    void (*glBufferData)(GLenum target, GLsizeiptr size, const void* data, GLenum usage) = nullptr;
    void (*glVertexAttribPointer)(GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const void* pointer) = nullptr;
    void (*glEnableVertexAttribArray)(GLuint index) = nullptr;
    void (*glDrawArrays)(GLenum mode, GLint first, GLsizei count) = nullptr;
    void (*glGenTextures)(GLsizei n, GLuint* textures) = nullptr;
    void (*glDeleteTextures)(GLsizei n, const GLuint* textures) = nullptr;
    void (*glBindTexture)(GLenum target, GLuint texture) = nullptr;
    void (*glActiveTexture)(GLenum texture) = nullptr;
    void (*glTexParameteri)(GLenum target, GLenum pname, GLint param) = nullptr;
    void (*glTexImage2D)(GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLint border, GLenum format, GLenum type, const void* pixels) = nullptr;
    void (*glTexSubImage2D)(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLenum type, const void* pixels) = nullptr;
    GLuint (*glCreateShader)(GLenum type) = nullptr;
    void (*glDeleteShader)(GLuint shader) = nullptr;
    void (*glShaderSource)(GLuint shader, GLsizei count, const GLchar* const* string, const GLint* length) = nullptr;
    void (*glCompileShader)(GLuint shader) = nullptr;
    void (*glGetShaderiv)(GLuint shader, GLenum pname, GLint* params) = nullptr;
    void (*glGetShaderInfoLog)(GLuint shader, GLsizei bufSize, GLsizei* length, GLchar* infoLog) = nullptr;
    GLuint (*glCreateProgram)() = nullptr;
    void (*glDeleteProgram)(GLuint program) = nullptr;
    void (*glAttachShader)(GLuint program, GLuint shader) = nullptr;
    void (*glLinkProgram)(GLuint program) = nullptr;
    void (*glGetProgramiv)(GLuint program, GLenum pname, GLint* params) = nullptr;
    void (*glGetProgramInfoLog)(GLuint program, GLsizei bufSize, GLsizei* length, GLchar* infoLog) = nullptr;
    void (*glUseProgram)(GLuint program) = nullptr;
    GLint (*glGetUniformLocation)(GLuint program, const GLchar* name) = nullptr;
    void (*glUniform1i)(GLint location, GLint v0) = nullptr;
    void (*glUniform1f)(GLint location, GLfloat v0) = nullptr;
};

Functions& api();
bool load_gl(GetProcFn custom_loader = nullptr);

} // namespace srt::gl
