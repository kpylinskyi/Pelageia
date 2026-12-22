#include "app/window.hpp"
#include "core/config.hpp"
#include "core/file.hpp"
#include "core/logging.hpp"
#include "core/paths.hpp"
#include "gl/debug.hpp"
#include "gl/shader.hpp"

#include <glad/gl.h>
#include <spdlog/spdlog.h>

#include <array>
#include <cstdio>
#include <cstdlib>
#include <exception>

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

        const pel::gl::Program program{shaders, "triangle"};

        GLuint vao = 0;
        glCreateVertexArrays(1, &vao);

        while (!window.should_close())
        {
            pel::Window::poll_events();

            const auto [width, height] = window.framebuffer_size();
            glViewport(0, 0, width, height);
            glClearColor(0.09f, 0.11f, 0.15f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);

            program.use();
            glBindVertexArray(vao);
            glDrawArrays(GL_TRIANGLES, 0, 3);

            window.swap_buffers();
        }

        glDeleteVertexArrays(1, &vao);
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
