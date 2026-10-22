#include "gl/gl_api.hpp"

#include <dlfcn.h>

namespace srt::gl {

namespace {

void* g_libgl = nullptr;

void* default_proc_loader(const char* name) {
    if (!g_libgl) {
        g_libgl = dlopen("libGL.so.1", RTLD_LAZY | RTLD_LOCAL);
        if (!g_libgl) {
            g_libgl = dlopen("libGL.so", RTLD_LAZY | RTLD_LOCAL);
        }
    }
    if (g_libgl) {
        if (void* sym = dlsym(g_libgl, name)) {
            return sym;
        }
    }
    return nullptr;
}

template <typename Fn>
bool load_sym(Fn& target, GetProcFn loader, const char* name) {
    void* ptr = loader ? loader(name) : nullptr;
    if (!ptr) {
        ptr = default_proc_loader(name);
    }
    target = reinterpret_cast<Fn>(ptr);
    return target != nullptr;
}

} // namespace

Functions& api() {
    static Functions instance;
    return instance;
}

bool load_gl(GetProcFn custom_loader) {
    Functions& f = api();
    bool ok = true;
    ok &= load_sym(f.glClearColor, custom_loader, "glClearColor");
    ok &= load_sym(f.glClear, custom_loader, "glClear");
    ok &= load_sym(f.glViewport, custom_loader, "glViewport");
    ok &= load_sym(f.glGenVertexArrays, custom_loader, "glGenVertexArrays");
    ok &= load_sym(f.glDeleteVertexArrays, custom_loader, "glDeleteVertexArrays");
    ok &= load_sym(f.glBindVertexArray, custom_loader, "glBindVertexArray");
    ok &= load_sym(f.glGenBuffers, custom_loader, "glGenBuffers");
    ok &= load_sym(f.glDeleteBuffers, custom_loader, "glDeleteBuffers");
    ok &= load_sym(f.glBindBuffer, custom_loader, "glBindBuffer");
    ok &= load_sym(f.glBufferData, custom_loader, "glBufferData");
    ok &= load_sym(f.glVertexAttribPointer, custom_loader, "glVertexAttribPointer");
    ok &= load_sym(f.glEnableVertexAttribArray, custom_loader, "glEnableVertexAttribArray");
    ok &= load_sym(f.glDrawArrays, custom_loader, "glDrawArrays");
    ok &= load_sym(f.glGenTextures, custom_loader, "glGenTextures");
    ok &= load_sym(f.glDeleteTextures, custom_loader, "glDeleteTextures");
    ok &= load_sym(f.glBindTexture, custom_loader, "glBindTexture");
    ok &= load_sym(f.glActiveTexture, custom_loader, "glActiveTexture");
    ok &= load_sym(f.glTexParameteri, custom_loader, "glTexParameteri");
    ok &= load_sym(f.glTexImage2D, custom_loader, "glTexImage2D");
    ok &= load_sym(f.glTexSubImage2D, custom_loader, "glTexSubImage2D");
    ok &= load_sym(f.glCreateShader, custom_loader, "glCreateShader");
    ok &= load_sym(f.glDeleteShader, custom_loader, "glDeleteShader");
    ok &= load_sym(f.glShaderSource, custom_loader, "glShaderSource");
    ok &= load_sym(f.glCompileShader, custom_loader, "glCompileShader");
    ok &= load_sym(f.glGetShaderiv, custom_loader, "glGetShaderiv");
    ok &= load_sym(f.glGetShaderInfoLog, custom_loader, "glGetShaderInfoLog");
    ok &= load_sym(f.glCreateProgram, custom_loader, "glCreateProgram");
    ok &= load_sym(f.glDeleteProgram, custom_loader, "glDeleteProgram");
    ok &= load_sym(f.glAttachShader, custom_loader, "glAttachShader");
    ok &= load_sym(f.glLinkProgram, custom_loader, "glLinkProgram");
    ok &= load_sym(f.glGetProgramiv, custom_loader, "glGetProgramiv");
    ok &= load_sym(f.glGetProgramInfoLog, custom_loader, "glGetProgramInfoLog");
    ok &= load_sym(f.glUseProgram, custom_loader, "glUseProgram");
    ok &= load_sym(f.glGetUniformLocation, custom_loader, "glGetUniformLocation");
    ok &= load_sym(f.glUniform1i, custom_loader, "glUniform1i");
    ok &= load_sym(f.glUniform1f, custom_loader, "glUniform1f");
    return ok;
}

} // namespace srt::gl
