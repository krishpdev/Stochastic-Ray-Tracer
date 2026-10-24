#pragma once

#include "gl/gl_api.hpp"
#include "gl/shader.hpp"
#include "render/camera.hpp"
#include "render/path_tracer.hpp"
#include "render/scene.hpp"
#include <string>

namespace srt::gl {

class GLViewer {
public:
    GLViewer(int width, int height);
    ~GLViewer();

    GLViewer(const GLViewer&) = delete;
    GLViewer& operator=(const GLViewer&) = delete;

    // Runs an interactive OpenGL window if GLFW is available.
    // Returns false if interactive OpenGL cannot be initialized (e.g., headless).
    bool run_interactive(const Scene& scene,
                         const Camera& camera,
                         PathTracer& tracer,
                         uint32_t target_samples,
                         const std::string& shader_dir);

private:
    bool init_gl_resources(const std::string& shader_dir);
    void upload_frame(const float* rgba_data);
    void draw_frame();
    void cleanup_gl_resources();

    int width_;
    int height_;
    GLuint vao_ = 0;
    GLuint vbo_ = 0;
    GLuint tex_ = 0;
    ShaderProgram shader_;
};

} // namespace srt::gl
