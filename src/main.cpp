#include "app/window.hpp"
#include "core/config.hpp"
#include "gl/debug.hpp"

#include <glad/gl.h>

#include <cstdlib>
#include <exception>
#include <iostream>

int main()
{
    try
    {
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
        std::cerr << "Fatal: " << e.what() << '\n';
        return EXIT_FAILURE;
    }
    catch (...)
    {
        std::cerr << "Fatal: unknown exception\n";
        return EXIT_FAILURE;
    }
}
