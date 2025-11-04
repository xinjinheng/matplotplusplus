//
// Created by Alan Freitas on 26/08/20.
//

#include "opengl_embed.h"
#include <future>
#include <iostream>
#include <matplot/core/figure_registry.h>
#include <matplot/core/figure_type.h>
#include <matplot/util/common.h>
#include <thread>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

namespace matplot::backend {

    opengl_embed::opengl_embed() { create_shaders(); }

    opengl_embed::opengl_embed(bool create_shaders_at_construction) {
        if (create_shaders_at_construction) {
            create_shaders();
        }
    }

    void opengl_embed::create_shaders() {
        // Create 2D shaders
        const char *draw_2d_single_color_vertex_shader_source = 
            "#version 330 core\n"
            "layout (location = 0) in vec2 aPos;\n"
            "uniform float windowHeight;\n"
            "uniform float windowWidth;\n"
            "void main()\n"
            "{\n"
            "   gl_Position = vec4((aPos.x/windowWidth)*2-1, (aPos.y/windowHeight)*2-1, 0.0, 1.0);"
            "}\0";
        unsigned int draw_2d_single_color_vertex_shader;
        draw_2d_single_color_vertex_shader = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(draw_2d_single_color_vertex_shader, 1, &draw_2d_single_color_vertex_shader_source, NULL);
        glCompileShader(draw_2d_single_color_vertex_shader);
        int success;
        char info_log[512];
        glGetShaderiv(draw_2d_single_color_vertex_shader, GL_COMPILE_STATUS, &success);
        if (!success) {
            glGetShaderInfoLog(draw_2d_single_color_vertex_shader, 512, NULL, info_log);
            throw std::runtime_error(
                std::string("ERROR::SHADER::VERTEX::COMPILATION_FAILED\n") +
                info_log);
        }

        // create and compile 2D fragment shader
        const char *draw_2d_single_color_fragment_shader_source = 
            "#version 330 core\n"
            "out vec4 FragColor;\n"
            "\n"
            "uniform vec4 ourColor;\n"
            "\n"
            "void main()\n"
            "{\n"
            "    FragColor = ourColor;\n"
            "}";
        unsigned int draw_2d_single_color_fragment_shader;
        draw_2d_single_color_fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(draw_2d_single_color_fragment_shader, 1, &draw_2d_single_color_fragment_shader_source, NULL);
        glCompileShader(draw_2d_single_color_fragment_shader);
        glGetShaderiv(draw_2d_single_color_fragment_shader, GL_COMPILE_STATUS, &success);
        if (!success) {
            glGetShaderInfoLog(draw_2d_single_color_fragment_shader, 512, NULL, info_log);
            throw std::runtime_error(
                std::string("ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n") +
                info_log);
        }

        // Link 2D shaders into shader program
        draw_2d_single_color_shader_program_ = glCreateProgram();
        glAttachShader(draw_2d_single_color_shader_program_, draw_2d_single_color_vertex_shader);
        glAttachShader(draw_2d_single_color_shader_program_, draw_2d_single_color_fragment_shader);
        glLinkProgram(draw_2d_single_color_shader_program_);
        // check if linking was successful
        glGetProgramiv(draw_2d_single_color_shader_program_, GL_LINK_STATUS, &success);
        if (!success) {
            glGetProgramInfoLog(draw_2d_single_color_shader_program_, 512, NULL, info_log);
            throw std::runtime_error(
                std::string("ERROR::SHADER_PROGRAM::LINKING_FAILED\n") +
                info_log);
        }

        // Delete the 2D shader objects
        glDeleteShader(draw_2d_single_color_vertex_shader);
        glDeleteShader(draw_2d_single_color_fragment_shader);

        // Create 3D shaders
        const char *draw_3d_single_color_vertex_shader_source = 
            "#version 330 core\n"
            "layout (location = 0) in vec3 aPos;\n"
            "uniform mat4 projection;\n"
            "uniform mat4 view;\n"
            "uniform mat4 model;\n"
            "void main()\n"
            "{\n"
            "   gl_Position = projection * view * model * vec4(aPos, 1.0);\n"
            "}\0";
        unsigned int draw_3d_single_color_vertex_shader;
        draw_3d_single_color_vertex_shader = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(draw_3d_single_color_vertex_shader, 1, &draw_3d_single_color_vertex_shader_source, NULL);
        glCompileShader(draw_3d_single_color_vertex_shader);
        glGetShaderiv(draw_3d_single_color_vertex_shader, GL_COMPILE_STATUS, &success);
        if (!success) {
            glGetShaderInfoLog(draw_3d_single_color_vertex_shader, 512, NULL, info_log);
            throw std::runtime_error(
                std::string("ERROR::SHADER::3D_VERTEX::COMPILATION_FAILED\n") +
                info_log);
        }

        // create and compile 3D fragment shader
        const char *draw_3d_single_color_fragment_shader_source = 
            "#version 330 core\n"
            "out vec4 FragColor;\n"
            "\n"
            "uniform vec4 ourColor;\n"
            "\n"
            "void main()\n"
            "{\n"
            "    FragColor = ourColor;\n"
            "}";
        unsigned int draw_3d_single_color_fragment_shader;
        draw_3d_single_color_fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(draw_3d_single_color_fragment_shader, 1, &draw_3d_single_color_fragment_shader_source, NULL);
        glCompileShader(draw_3d_single_color_fragment_shader);
        glGetShaderiv(draw_3d_single_color_fragment_shader, GL_COMPILE_STATUS, &success);
        if (!success) {
            glGetShaderInfoLog(draw_3d_single_color_fragment_shader, 512, NULL, info_log);
            throw std::runtime_error(
                std::string("ERROR::SHADER::3D_FRAGMENT::COMPILATION_FAILED\n") +
                info_log);
        }

        // Link 3D shaders into shader program
        draw_3d_single_color_shader_program_ = glCreateProgram();
        glAttachShader(draw_3d_single_color_shader_program_, draw_3d_single_color_vertex_shader);
        glAttachShader(draw_3d_single_color_shader_program_, draw_3d_single_color_fragment_shader);
        glLinkProgram(draw_3d_single_color_shader_program_);
        // check if linking was successful
        glGetProgramiv(draw_3d_single_color_shader_program_, GL_LINK_STATUS, &success);
        if (!success) {
            glGetProgramInfoLog(draw_3d_single_color_shader_program_, 512, NULL, info_log);
            throw std::runtime_error(
                std::string("ERROR::SHADER_PROGRAM::3D_LINKING_FAILED\n") +
                info_log);
        }

        // Delete the 3D shader objects
        glDeleteShader(draw_3d_single_color_vertex_shader);
        glDeleteShader(draw_3d_single_color_fragment_shader);

//        glGetIntegerv(GL_MAX_VERTEX_ATTRIBS, &n_vertex_attributes_available_);
//        std::cout << "Maximum number of vertex attributes supported: " << n_vertex_attributes_available_ << std::endl;
    }

    opengl_embed::~opengl_embed() {
        stop_real_time_update();
        glDeleteProgram(draw_2d_single_color_shader_program_);
        glDeleteProgram(draw_3d_single_color_shader_program_);
    }

    bool opengl_embed::is_interactive() { return true; }

    const std::string &opengl_embed::output() {
        throw std::logic_error("output not implemented yet");
    }

    const std::string &opengl_embed::output_format() {
        throw std::logic_error("output_format not implemented yet");
    }

    bool opengl_embed::output(const std::string &filename) {
        throw std::logic_error("output not implemented yet");
    }

    bool opengl_embed::output(const std::string &filename,
                          const std::string &file_format) {
        throw std::logic_error("output not implemented yet");
    }

    unsigned int opengl_embed::width() {
        GLint m_viewport[4];
        glGetIntegerv( GL_VIEWPORT, m_viewport );
        return m_viewport[2];
    }

    unsigned int opengl_embed::height() {
        GLint m_viewport[4];
        glGetIntegerv( GL_VIEWPORT, m_viewport );
        return m_viewport[3];
    }

    void opengl_embed::width(unsigned int new_width) {
        throw std::logic_error("width not implemented yet");
    }

    void opengl_embed::height(unsigned int new_height) {
        throw std::logic_error("height not implemented yet");
    }

    unsigned int opengl_embed::position_x() {
        throw std::logic_error("position_x not implemented yet");
    }

    unsigned int opengl_embed::position_y() {
        throw std::logic_error("position_y not implemented yet");
    }

    void opengl_embed::position_x(unsigned int new_position_x) {
        throw std::logic_error("position_x not implemented yet");
    }

    void opengl_embed::position_y(unsigned int new_position_y) {
        throw std::logic_error("position_y not implemented yet");
    }

    bool opengl_embed::new_frame() { return true; }

    bool opengl_embed::render_data() {
        return true;
    }

    void opengl_embed::draw_rectangle(const double x1, const double x2,
                                           const double y1, const double y2,
                                           const std::array<float, 4> &color) {
        // Create and bind vertex array object
        unsigned int VAO;
        glGenVertexArrays(1, &VAO);
        glBindVertexArray(VAO);

        // Copy vertex data into the buffer's memory
        std::vector<float> vertices = {
            // x, y, z, r, g, b
            static_cast<float>(x2), static_cast<float>(y2), // top right
            static_cast<float>(x2), static_cast<float>(y1), // bottom right
            static_cast<float>(x1), static_cast<float>(y1), // bottom left
            static_cast<float>(x1), static_cast<float>(y2)  // top left
        };

        // Create and bind vertex buffer object
        unsigned int VBO;
        glGenBuffers(1, &VBO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_DYNAMIC_DRAW);

        std::vector<unsigned int> indices = {  // note that we start from 0!
            0, 1, 3,   // first triangle
            1, 2, 3    // second triangle
        };

        // Element buffer
        unsigned int EBO;
        glGenBuffers(1, &EBO);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_DYNAMIC_DRAW);

        // Set the vertex attributes pointers
        int vertex_attribute_location = 0;
        size_t stride = 2 * sizeof(float);
        glVertexAttribPointer(vertex_attribute_location, 2, GL_FLOAT, GL_FALSE, static_cast<GLsizei>(stride), (void *)0);
        glEnableVertexAttribArray(0);

        // Set the color attribute pointers
        // int color_attribute_location = 1;
        // glVertexAttribPointer(color_attribute_location, 3, GL_FLOAT, GL_FALSE, stride, (void *)(3*sizeof(float)));
        // glEnableVertexAttribArray(1);

        // Activate our shader program
        glUseProgram(draw_2d_single_color_shader_program_);

        // Set window size
        int windowHeightLocation = glGetUniformLocation(draw_2d_single_color_shader_program_, "windowHeight");
        if (windowHeightLocation == -1) {
            throw std::runtime_error("can't find uniform location");
        }
        glUniform1f(windowHeightLocation, static_cast<float>(height()));

        int windowWidthLocation = glGetUniformLocation(draw_2d_single_color_shader_program_, "windowWidth");
        if (windowWidthLocation == -1) {
            throw std::runtime_error("can't find uniform location");
        }
        glUniform1f(windowWidthLocation, static_cast<float>(width()));

        // Set color
        int vertexColorLocation = glGetUniformLocation(draw_2d_single_color_shader_program_, "ourColor");
        if (vertexColorLocation == -1) {
            throw std::runtime_error("can't find uniform location");
        }
        glUniform4f(vertexColorLocation, color[1], color[2], color[3], 1.f-color[0]);

        // Bind element buffer
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indices.size()), GL_UNSIGNED_INT, nullptr);

        // Unbind our vertex array
        glBindVertexArray(0);

        glDeleteBuffers(1, &EBO);
        glDeleteVertexArrays(1, &VAO);
        glDeleteBuffers(1, &VBO);
    }

    void opengl_embed::draw_background(const std::array<float, 4> &color) {
        glClearColor(color[1], color[2], color[3], 1.f - color[0]);
        glClear(GL_COLOR_BUFFER_BIT);
    }

    void opengl_embed::show(class matplot::figure_type *f) {
        backend_interface::show(f);
    }

    bool opengl_embed::supports_fonts() { return false; }

    void opengl_embed::draw_path(const std::vector<double> &x,
                             const std::vector<double> &y,
                             const std::array<float, 4> &color) {
        // Copy vertex data into the buffer's memory
        std::vector<float> vertices;
        for (size_t i = 0; i < x.size(); ++i) {
            vertices.emplace_back(static_cast<float>(x[i]));
            vertices.emplace_back(static_cast<float>(y[i]));
        }

        // Create and bind vertex array object
        unsigned int VAO;
        glGenVertexArrays(1, &VAO);
        glBindVertexArray(VAO);

        // Create and bind vertex buffer object
        unsigned int VBO;
        glGenBuffers(1, &VBO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_DYNAMIC_DRAW);

        // Set the vertex attributes pointers
        int vertex_attribute_location = 0;
        size_t stride = 2 * sizeof(float);
        glVertexAttribPointer(vertex_attribute_location, 2, GL_FLOAT, GL_FALSE, static_cast<GLsizei>(stride), (void *)0);
        glEnableVertexAttribArray(0);

        // Activate our shader program
        glUseProgram(draw_2d_single_color_shader_program_);

        // Set window size
        int windowHeightLocation = glGetUniformLocation(draw_2d_single_color_shader_program_, "windowHeight");
        if (windowHeightLocation == -1) {
            throw std::runtime_error("can't find uniform location");
        }
        glUniform1f(windowHeightLocation, static_cast<float>(height()));

        int windowWidthLocation = glGetUniformLocation(draw_2d_single_color_shader_program_, "windowWidth");
        if (windowWidthLocation == -1) {
            throw std::runtime_error("can't find uniform location");
        }
        glUniform1f(windowWidthLocation, static_cast<float>(width()));

        // Set color
        int vertexColorLocation = glGetUniformLocation(draw_2d_single_color_shader_program_, "ourColor");
        if (vertexColorLocation == -1) {
            throw std::runtime_error("can't find uniform location");
        }
        glUniform4f(vertexColorLocation, color[1], color[2], color[3], 1.f-color[0]);

        // Bind element buffer
        glBindVertexArray(VAO);
        glDrawArrays(GL_LINE_STRIP, 0, static_cast<GLsizei>(x.size()));

        // Unbind our vertex array
        glBindVertexArray(0);

        glDeleteVertexArrays(1, &VAO);
        glDeleteBuffers(1, &VBO);
    }

    void opengl_embed::draw_markers(const std::vector<double> &x,
                                const std::vector<double> &y,
                                const std::vector<double> &z) {
        throw std::logic_error("draw_markers not implemented yet");
    }

    void opengl_embed::draw_text(const std::vector<double> &x,
                             const std::vector<double> &y,
                             const std::vector<double> &z) {
        throw std::logic_error("draw_text not implemented yet");
    }

    void opengl_embed::draw_image(const std::vector<std::vector<double>> &x,
                              const std::vector<std::vector<double>> &y,
                              const std::vector<std::vector<double>> &z) {
        throw std::logic_error("draw_image not implemented yet");
    }

    void opengl_embed::start_real_time_update(std::function<void()> update_function,
                                             uint32_t update_interval_ms) {
        stop_real_time_update();
        real_time_update_function_ = std::move(update_function);
        real_time_update_interval_ms_ = update_interval_ms;
        real_time_update_running_ = true;
        real_time_update_thread_ = std::thread([this]() {
            while (real_time_update_running_) {
                auto start_time = std::chrono::high_resolution_clock::now();
                real_time_update_function_();
                auto end_time = std::chrono::high_resolution_clock::now();
                auto elapsed_ms = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time).count();
                if (elapsed_ms < real_time_update_interval_ms_) {
                    std::this_thread::sleep_for(std::chrono::milliseconds(real_time_update_interval_ms_ - elapsed_ms));
                }
            }
        });
    }

    void opengl_embed::stop_real_time_update() {
        real_time_update_running_ = false;
        if (real_time_update_thread_.joinable()) {
            real_time_update_thread_.join();
        }
    }

    void opengl_embed::sampling_rate(double sampling_rate_hz) {
        sampling_rate_hz_ = sampling_rate_hz;
    }

    double opengl_embed::sampling_rate() const {
        return sampling_rate_hz_;
    }

    void opengl_embed::buffer_size(size_t buffer_size) {
        data_buffer_size_ = buffer_size;
    }

    size_t opengl_embed::buffer_size() const {
        return data_buffer_size_;
    }

    void opengl_embed::draw_mesh(const std::vector<double> &x,
                                const std::vector<double> &y,
                                const std::vector<double> &z,
                                const std::vector<unsigned int> &indices,
                                const std::array<float, 4> &color) {
        // Create and bind vertex array object
        unsigned int VAO;
        glGenVertexArrays(1, &VAO);
        glBindVertexArray(VAO);

        // Copy vertex data into the buffer's memory
        std::vector<float> vertices;
        for (size_t i = 0; i < x.size(); ++i) {
            vertices.emplace_back(static_cast<float>(x[i]));
            vertices.emplace_back(static_cast<float>(y[i]));
            vertices.emplace_back(static_cast<float>(z[i]));
        }

        // Create and bind vertex buffer object
        unsigned int VBO;
        glGenBuffers(1, &VBO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_DYNAMIC_DRAW);

        // Element buffer
        unsigned int EBO;
        glGenBuffers(1, &EBO);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_DYNAMIC_DRAW);

        // Set the vertex attributes pointers
        int vertex_attribute_location = 0;
        size_t stride = 3 * sizeof(float);
        glVertexAttribPointer(vertex_attribute_location, 3, GL_FLOAT, GL_FALSE, static_cast<GLsizei>(stride), (void *)0);
        glEnableVertexAttribArray(0);

        // Activate our 3D shader program
        glUseProgram(draw_3d_single_color_shader_program_);

        // Set color
        int vertexColorLocation = glGetUniformLocation(draw_3d_single_color_shader_program_, "ourColor");
        if (vertexColorLocation == -1) {
            throw std::runtime_error("can't find uniform location");
        }
        glUniform4f(vertexColorLocation, color[1], color[2], color[3], 1.f - color[0]);

        // Set up projection matrix
        float aspect_ratio = static_cast<float>(width()) / static_cast<float>(height());
        float z_near = 0.1f;
        float z_far = 100.0f;
        glm::mat4 projection = glm::perspective(glm::radians(45.0f), aspect_ratio, z_near, z_far);
        int projectionLocation = glGetUniformLocation(draw_3d_single_color_shader_program_, "projection");
        glUniformMatrix4fv(projectionLocation, 1, GL_FALSE, glm::value_ptr(projection));

        // Set up view matrix using camera position and front vector
        glm::mat4 view = glm::lookAt(camera_position_, camera_position_ + camera_front_, camera_up_);
        int viewLocation = glGetUniformLocation(draw_3d_single_color_shader_program_, "view");
        glUniformMatrix4fv(viewLocation, 1, GL_FALSE, glm::value_ptr(view));

        // Set up model matrix (identity matrix for now)
        glm::mat4 model = glm::mat4(1.0f);
        int modelLocation = glGetUniformLocation(draw_3d_single_color_shader_program_, "model");
        glUniformMatrix4fv(modelLocation, 1, GL_FALSE, glm::value_ptr(model));

        // Enable depth testing for 3D rendering
        glEnable(GL_DEPTH_TEST);

        // Bind element buffer and draw
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indices.size()), GL_UNSIGNED_INT, nullptr);

        // Disable depth testing for 2D rendering
        glDisable(GL_DEPTH_TEST);

        // Unbind our vertex array
        glBindVertexArray(0);

        glDeleteBuffers(1, &EBO);
        glDeleteVertexArrays(1, &VAO);
        glDeleteBuffers(1, &VBO);
    }

    void opengl_embed::draw_surface(const std::vector<double> &x,
                                   const std::vector<double> &y,
                                   const std::vector<double> &z,
                                   const std::array<float, 4> &color) {
        // For a surface, we assume x and y are 1D arrays defining a grid,
        // and z is a 2D array with z[i][j] = f(x[i], y[j])
        if (x.size() == 0 || y.size() == 0 || z.size() != x.size() || z[0].size() != y.size()) {
            throw std::invalid_argument("Invalid dimensions for surface plot");
        }

        // Create vertices and indices for the surface
        std::vector<float> vertices;
        std::vector<unsigned int> indices;

        for (size_t i = 0; i < x.size(); ++i) {
            for (size_t j = 0; j < y.size(); ++j) {
                vertices.emplace_back(static_cast<float>(x[i]));
                vertices.emplace_back(static_cast<float>(y[j]));
                vertices.emplace_back(static_cast<float>(z[i][j]));
            }
        }

        // Create indices for triangles
        for (size_t i = 0; i < x.size() - 1; ++i) {
            for (size_t j = 0; j < y.size() - 1; ++j) {
                // First triangle: (i,j), (i+1,j), (i,j+1)
                indices.push_back(i * y.size() + j);
                indices.push_back((i + 1) * y.size() + j);
                indices.push_back(i * y.size() + j + 1);

                // Second triangle: (i+1,j), (i+1,j+1), (i,j+1)
                indices.push_back((i + 1) * y.size() + j);
                indices.push_back((i + 1) * y.size() + j + 1);
                indices.push_back(i * y.size() + j + 1);
            }
        }

        // Draw the mesh
        draw_mesh(x, y, z, indices, color);
    }

    void opengl_embed::draw_triangle(const std::vector<double> &x,
                                 const std::vector<double> &y,
                                 const std::vector<double> &z) {
        if (x.size() != 3 || y.size() != 3 || z.size() != 3) {
            throw std::invalid_argument("Triangle must have exactly 3 vertices");
        }

        std::vector<unsigned int> indices = {0, 1, 2};
        draw_mesh(x, y, z, indices, {0.0f, 0.0f, 0.0f, 1.0f});
    }

    void opengl_embed::process_input(GLFWwindow *window) {
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
            glfwSetWindowShouldClose(window, true);
        }

        float camera_speed = 2.5f * 0.016f; // Assuming 60 FPS
        static glm::vec3 camera_position = glm::vec3(0.0f, 0.0f, 5.0f);
        static glm::vec3 camera_front = glm::vec3(0.0f, 0.0f, -1.0f);
        static glm::vec3 camera_up = glm::vec3(0.0f, 1.0f, 0.0f);

        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
            camera_position += camera_speed * camera_front;
        }
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
            camera_position -= camera_speed * camera_front;
        }
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
            camera_position -= glm::normalize(glm::cross(camera_front, camera_up)) * camera_speed;
        }
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
            camera_position += glm::normalize(glm::cross(camera_front, camera_up)) * camera_speed;
        }
    }

    void opengl_embed::framebuffer_size_callback(GLFWwindow *window, int width, int height) {
        // Make sure the viewport matches the new window dimensions;
        // Note that width and height will be significantly larger than
        // specified on retina displays.
        glViewport(0, 0, width, height);
        auto f = gcf();
        auto b = f->backend();
        auto ogl_b = std::dynamic_pointer_cast<opengl_embed>(b);
        if (ogl_b != nullptr) {
            f->draw();
        }
    }

    void opengl_embed::mouse_callback(GLFWwindow *window, double xpos, double ypos) {
        static bool first_mouse = true;
        static double last_x = 400.0;
        static double last_y = 300.0;
        static float yaw = -90.0f;
        static float pitch = 0.0f;
        const float sensitivity = 0.1f;

        if (first_mouse) {
            last_x = xpos;
            last_y = ypos;
            first_mouse = false;
        }

        double xoffset = xpos - last_x;
        double yoffset = last_y - ypos; // Reversed since y-coordinates go from bottom to top
        last_x = xpos;
        last_y = ypos;

        xoffset *= sensitivity;
        yoffset *= sensitivity;

        yaw += static_cast<float>(xoffset);
        pitch += static_cast<float>(yoffset);

        // Make sure that when pitch is out of bounds, screen doesn't get flipped
        if (pitch > 89.0f) {
            pitch = 89.0f;
        }
        if (pitch < -89.0f) {
            pitch = -89.0f;
        }

        // Update camera_front vector using the updated Euler angles
        static glm::vec3 camera_front;
        camera_front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
        camera_front.y = sin(glm::radians(pitch));
        camera_front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
        camera_front = glm::normalize(camera_front);
    }

    void opengl_embed::scroll_callback(GLFWwindow *window, double xoffset, double yoffset) {
        static float fov = 45.0f;
        fov -= static_cast<float>(yoffset);
        if (fov < 1.0f) {
            fov = 1.0f;
        }
        if (fov > 45.0f) {
            fov = 45.0f;
        }
    }



} // namespace matplot::backend