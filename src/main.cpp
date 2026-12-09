#include "app/window.hpp"
#include "core/config.hpp"
#include "core/logging.hpp"
#include "gl/debug.hpp"

#include <glad/gl.h>
#include <spdlog/spdlog.h>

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

        while (!window.should_close())
        {
            pel::Window::poll_events();

            const auto [width, height] = window.framebuffer_size();
            glViewport(0, 0, width, height);
            glClearColor(0.09f, 0.11f, 0.15f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);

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
