//
// Created by Alan Freitas on 26/08/20.
//

#ifndef MATPLOTPLUSPLUS_OPENGL_EMBED_H
#define MATPLOTPLUSPLUS_OPENGL_EMBED_H

#include <matplot/detail/config.h>

#ifdef __APPLE__
/* Defined before OpenGL and GLUT includes to avoid deprecation messages on
 * Apple */
/* What the hell is Apple thinking? */
#define GL_SILENCE_DEPRECATION
#endif

/// Because OpenGL is only really a standard/specification it is up to
/// the driver manufacturer to implement the specification to a driver
/// that the specific graphics card supports. Since there are many
/// different versions of OpenGL drivers, the location of most of its
/// functions is not known at compile-time and needs to be queried at
/// run-time. GLAD is an open source library that manages all that
/// cumbersome work we talked about.
/// \see https://learnopengl.com/Getting-started/Creating-a-window
#include <glad/glad.h>

/// GLFW gives us the bare necessities required for rendering goodies
/// to the screen. It allows us to create an OpenGL context, define
/// window parameters, and handle user input
/// \see https://learnopengl.com/Getting-started/Creating-a-window
#include <GLFW/glfw3.h>

#include <matplot/backend/backend_interface.h>
#include <matplot/util/thread_safe_buffer.h>
#include <functional>
#include <thread>
#include <atomic>

namespace matplot::backend {
    class MATPLOT_EXPORTS opengl_embed : public backend_interface {
      public:
        opengl_embed();
        explicit opengl_embed(bool create_shaders);
        ~opengl_embed();

      public:
        bool is_interactive() override;
        const std::string &output() override;
        const std::string &output_format() override;
        bool output(const std::string &filename) override;
        bool output(const std::string &filename,
                    const std::string &file_format) override;
        unsigned int width() override;
        unsigned int height() override;
        void width(unsigned int new_width) override;
        void height(unsigned int new_height) override;
        unsigned int position_x() override;
        unsigned int position_y() override;
        void position_x(unsigned int new_position_x) override;
        void position_y(unsigned int new_position_y) override;
        bool new_frame() override;
        // This is only a demonstration that is blocking the main thread.
        // Because glfw does not work well with multiple threads,
        // the challenge is to run the rendering loop in another thread
        // while we see this function only to update what should be rendered.
        bool render_data() override;
        void show(matplot::figure_type *) override;
        bool supports_fonts() override;

        // Real-time data visualization functions
        void start_real_time_update(std::function<void()> update_function,
                                    uint32_t update_interval_ms = 16) override;
        void stop_real_time_update() override;
        void sampling_rate(double sampling_rate_hz) override;
        double sampling_rate() const override;
        void buffer_size(size_t buffer_size) override;
        size_t buffer_size() const override;

        // 3D rendering functions
        void draw_mesh(const std::vector<double> &x,
                     const std::vector<double> &y,
                     const std::vector<double> &z,
                     const std::vector<unsigned int> &indices,
                     const std::array<float, 4> &color = {0.0f, 0.0f, 0.0f, 1.0f}) override;
        void draw_surface(const std::vector<double> &x,
                        const std::vector<double> &y,
                        const std::vector<double> &z,
                        const std::array<float, 4> &color = {0.0f, 0.0f, 0.0f, 1.0f}) override;

      public:
        void draw_background(const std::array<float, 4> &color) override;
        void draw_rectangle(const double x1, const double x2,
                                      const double y1, const double y2,
                                      const std::array<float, 4> &color) override;
        void draw_path(const std::vector<double> &x,
                       const std::vector<double> &y,
                       const std::array<float, 4> &color) override;
        void draw_markers(const std::vector<double> &x,
                          const std::vector<double> &y,
                          const std::vector<double> &z = {}) override;
        void draw_text(const std::vector<double> &x,
                       const std::vector<double> &y,
                       const std::vector<double> &z = {}) override;
        void
        draw_image(const std::vector<std::vector<double>> &x,
                   const std::vector<std::vector<double>> &y,
                   const std::vector<std::vector<double>> &z = {}) override;
        void draw_triangle(const std::vector<double> &x,
                           const std::vector<double> &y,
                           const std::vector<double> &z = {}) override;

      public:
        static constexpr unsigned int default_screen_width = 560;
        static constexpr unsigned int default_screen_height = 420;

        /// \brief glfw: whenever the window size changed (by OS or user resize)
        /// this callback function executes
        static void framebuffer_size_callback(GLFWwindow *window, int width,
                                              int height);

        /// \brief Process all input
        /// Query GLFW whether relevant keys are pressed/released
        /// this frame and react accordingly
        static void process_input(GLFWwindow *window);

        void create_shaders();

      private:
        unsigned int draw_2d_single_color_shader_program_;
        unsigned int draw_3d_single_color_shader_program_;
        int n_vertex_attributes_available_;
        unsigned int height_{default_screen_height};
        unsigned int width_{default_screen_width};

        // Camera variables
        float camera_position_[3] = {0.0f, 0.0f, 5.0f};
        float camera_front_[3] = {0.0f, 0.0f, -1.0f};
        float camera_up_[3] = {0.0f, 1.0f, 0.0f};

        // Mouse variables
        float last_x_ = default_screen_width / 2.0f;
        float last_y_ = default_screen_height / 2.0f;
        bool first_mouse_ = true;
        float yaw_ = -90.0f;
        float pitch_ = 0.0f;
        float fov_ = 45.0f;

        // Mouse and scroll callbacks
        static void mouse_callback(GLFWwindow* window, double xpos, double ypos);
        static void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);

        // Real-time data visualization members
        std::thread real_time_update_thread_;
        std::atomic<bool> real_time_update_running_{false};
        std::function<void()> real_time_update_function_;
        uint32_t real_time_update_interval_ms_{16};
        double sampling_rate_hz_{1000.0};
        size_t data_buffer_size_{1000};
    };
} // namespace matplot::backend

#endif // MATPLOTPLUSPLUS_OPENGL_EMBED_H
