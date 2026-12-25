#include "pel/app/window.hpp"
#include "pel/core/config.hpp"
#include "pel/core/file.hpp"
#include "pel/core/logging.hpp"
#include "pel/core/paths.hpp"
#include "pel/gl/buffer.hpp"
#include "pel/gl/debug.hpp"
#include "pel/gl/shader.hpp"
#include "pel/gl/vertex_array.hpp"

#include <glad/gl.h>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <spdlog/spdlog.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <span>

namespace
{
    // Must match the inputs of triangle.vert.
    struct Vertex
    {
        glm::vec2 position; // location 0
        glm::vec3 color;    // location 1
    };
} // namespace

int main()
{
    try
    {
        const pel::ScopedLogging logging;
        spdlog::info("Pelageia starting");

        constexpr pel::WindowDesc desc{.debug_context = pel::debug_build};

        const pel::Window window{desc};

        if (desc.debug_context)
        {
            pel::gl::enable_debug_output();
        }

        const std::array shaders{
            pel::gl::Shader{pel::gl::ShaderStage::VERTEX,
                            pel::read_text_file(pel::shader_dir() / "triangle.vert"),
                            "triangle.vert"},
            pel::gl::Shader{pel::gl::ShaderStage::FRAGMENT,
                            pel::read_text_file(pel::shader_dir() / "triangle.frag"),
                            "triangle.frag"},
        };

        const pel::gl::Program program{shaders, "quad"};

        constexpr std::array vertices{
            Vertex{.position = {-0.5f, -0.5f}, .color = {1.0f, 1.0f, 0.0f}},
            Vertex{.position = {0.5f, -0.5f}, .color = {0.0f, 1.0f, 1.0f}},
            Vertex{.position = {-0.5f, 0.5f}, .color = {1.0f, 0.0f, 1.0f}},
            Vertex{.position = {0.5f, 0.5f}, .color = {1.0f, 1.0f, 1.0f}},
        };

        constexpr std::array<std::uint32_t, 6> indices{0, 1, 2, 2, 1, 3};

        // Declared before the vertex array: it refers to both buffers.
        const pel::gl::Buffer vertex_buffer{
            {.data = std::as_bytes(std::span{vertices}), .debug_name = "quad"}};

        const pel::gl::Buffer index_buffer{
            {.data = std::as_bytes(std::span{indices}), .debug_name = "quad indices"}};

        constexpr std::array attributes{
            pel::gl::VertexAttribute{
                .location = 0,
                .components = 2,
                .offset = static_cast<GLuint>(offsetof(Vertex, position)),
            },
            pel::gl::VertexAttribute{
                .location = 1,
                .components = 3,
                .offset = static_cast<GLuint>(offsetof(Vertex, color)),
            },
        };

        const pel::gl::VertexArray vertex_array{{.attributes = attributes, .debug_name = "quad"}};

        vertex_array.set_vertex_buffer(vertex_buffer, sizeof(Vertex));

        vertex_array.set_index_buffer(index_buffer);

        while (!window.should_close())
        {
            pel::Window::poll_events();

            const auto [width, height] = window.framebuffer_size();
            glViewport(0, 0, width, height);
            glClearColor(0.09f, 0.11f, 0.15f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);

            program.use();
            vertex_array.bind();
            glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indices.size()), GL_UNSIGNED_INT,
                           nullptr);

            window.swap_buffers();
        }
    }
    catch (const std::exception& e)
    {
        // spdlog is already shut down here: write with stdio
        std::fputs("Fatal: ", stderr);
        std::fputs(e.what(), stderr);
        std::fputc('\n', stderr);
        return EXIT_FAILURE;
    }
    catch (...)
    {
        // spdlog is already shut down here: write with stdio
        std::fputs("Fatal: unknown exception\n", stderr);
        return EXIT_FAILURE;
    }
}
