#include "gl/gl_viewer.hpp"

#include <iostream>
#include <sstream>

#if SRT_HAS_GLFW
#include <GLFW/glfw3.h>
#endif

namespace srt::gl {

GLViewer::GLViewer(int width, int height) : width_(width), height_(height) {}

GLViewer::~GLViewer() {
    cleanup_gl_resources();
}

bool GLViewer::init_gl_resources(const std::string& shader_dir) {
    auto& g = api();
    if (!shader_.load_from_files(shader_dir + "/display.vert", shader_dir + "/display.frag")) {
        return false;
    }

    // Fullscreen quad: (x, y, u, v)
    const float quad_vertices[] = {
        -1.0f, -1.0f, 0.0f, 0.0f,
         1.0f, -1.0f, 1.0f, 0.0f,
         1.0f,  1.0f, 1.0f, 1.0f,

        -1.0f, -1.0f, 0.0f, 0.0f,
         1.0f,  1.0f, 1.0f, 1.0f,
        -1.0f,  1.0f, 0.0f, 1.0f
    };

    g.glGenVertexArrays(1, &vao_);
    g.glGenBuffers(1, &vbo_);
    g.glBindVertexArray(vao_);
    g.glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    g.glBufferData(GL_ARRAY_BUFFER, sizeof(quad_vertices), quad_vertices, GL_STATIC_DRAW);

    g.glEnableVertexAttribArray(0);
    g.glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), nullptr);
    g.glEnableVertexAttribArray(1);
    g.glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float),
                            reinterpret_cast<const void*>(2 * sizeof(float)));

    g.glGenTextures(1, &tex_);
    g.glBindTexture(GL_TEXTURE_2D, tex_);
    g.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, static_cast<GLint>(GL_LINEAR));
    g.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, static_cast<GLint>(GL_LINEAR));
    g.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, static_cast<GLint>(GL_CLAMP_TO_EDGE));
    g.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, static_cast<GLint>(GL_CLAMP_TO_EDGE));
    g.glTexImage2D(GL_TEXTURE_2D, 0, static_cast<GLint>(GL_RGBA32F),
                   width_, height_, 0, GL_RGBA, GL_FLOAT, nullptr);

    return true;
}

void GLViewer::upload_frame(const float* rgba_data) {
    auto& g = api();
    g.glBindTexture(GL_TEXTURE_2D, tex_);
    g.glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, width_, height_, GL_RGBA, GL_FLOAT, rgba_data);
}

void GLViewer::draw_frame() {
    auto& g = api();
    g.glClearColor(0.05f, 0.05f, 0.06f, 1.0f);
    g.glClear(GL_COLOR_BUFFER_BIT);

    shader_.use();
    shader_.set_int("uAccumTex", 0);
    shader_.set_float("uExposure", 1.0f);

    g.glActiveTexture(GL_TEXTURE0);
    g.glBindTexture(GL_TEXTURE_2D, tex_);
    g.glBindVertexArray(vao_);
    g.glDrawArrays(GL_TRIANGLES, 0, 6);
}

void GLViewer::cleanup_gl_resources() {
    auto& g = api();
    if (tex_ != 0 && g.glDeleteTextures) {
        g.glDeleteTextures(1, &tex_);
        tex_ = 0;
    }
    if (vbo_ != 0 && g.glDeleteBuffers) {
        g.glDeleteBuffers(1, &vbo_);
        vbo_ = 0;
    }
    if (vao_ != 0 && g.glDeleteVertexArrays) {
        g.glDeleteVertexArrays(1, &vao_);
        vao_ = 0;
    }
}

bool GLViewer::run_interactive(const Scene& scene,
                               const Camera& camera,
                               PathTracer& tracer,
                               uint32_t target_samples,
                               const std::string& shader_dir) {
#if SRT_HAS_GLFW
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW." << std::endl;
        return false;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

    GLFWwindow* window = glfwCreateWindow(width_, height_, "Stochastic Ray Tracer - Low-Poly Monkey", nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create GLFW window." << std::endl;
        glfwTerminate();
        return false;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    if (!load_gl(reinterpret_cast<GetProcFn>(glfwGetProcAddress))) {
        std::cerr << "Failed to load OpenGL 3.3 functions." << std::endl;
        glfwDestroyWindow(window);
        glfwTerminate();
        return false;
    }

    if (!init_gl_resources(shader_dir)) {
        glfwDestroyWindow(window);
        glfwTerminate();
        return false;
    }

    api().glViewport(0, 0, width_, height_);

    while (!glfwWindowShouldClose(window)) {
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
            glfwSetWindowShouldClose(window, GLFW_TRUE);
        }

        if (tracer.sample_count() < target_samples) {
            tracer.render_sample_pass(scene, camera);
            upload_frame(tracer.linear_rgba_buffer().data());

            std::ostringstream title;
            title << "Stochastic Ray Tracer - Low-Poly Monkey ["
                  << tracer.sample_count() << "/" << target_samples << " spp]";
            glfwSetWindowTitle(window, title.str().c_str());
        }

        draw_frame();
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    cleanup_gl_resources();
    glfwDestroyWindow(window);
    glfwTerminate();
    return true;
#else
    (void)scene;
    (void)camera;
    (void)tracer;
    (void)target_samples;
    (void)shader_dir;
    std::cerr << "Interactive GLFW support is not enabled in this build." << std::endl;
    return false;
#endif
}

} // namespace srt::gl
