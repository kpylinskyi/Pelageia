#include "app/window.hpp"

#include <glad/gl.h> // before GLFW
#include <GLFW/glfw3.h>

#include <cassert>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

namespace pel
{
    namespace
    {
        // Not thread-safe: GLFW may only be used from the main thread.
        int g_window_count = 0;

        void glfw_error_callback(const int error, const char* description) noexcept
        {
            // GLFW error codes are hex constants.
            std::cerr << "GLFW [0x" << std::hex << error << std::dec << "]: " << description
                      << '\n';
        }

        void acquire_glfw()
        {
            if (g_window_count++ == 0)
            {
                glfwSetErrorCallback(glfw_error_callback);
                if (!glfwInit())
                {
                    g_window_count = 0;
                    throw std::runtime_error("GLFW initialization failed");
                }
            }
        }

        void release_glfw()
        {
            if (--g_window_count == 0)
            {
                glfwTerminate();
            }
        }
    } // namespace

    Window::Window(const WindowDesc& desc)
    {
        acquire_glfw();

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, desc.debug_context ? GLFW_TRUE : GLFW_FALSE);

        const std::string title{desc.title};
        m_window =
            glfwCreateWindow(desc.size.width, desc.size.height, title.c_str(), nullptr, nullptr);

        if (!m_window)
        {
            release_glfw();
            throw std::runtime_error("glfwCreateWindow failed (is OpenGL 4.6 supported?)");
        }

        glfwMakeContextCurrent(m_window);

        if (!gladLoadGL(glfwGetProcAddress))
        {
            destroy();
            throw std::runtime_error("gladLoadGL failed");
        }

        set_vsync(desc.vsync);
    }

    Window::~Window()
    {
        destroy();
    }

    Window::Window(Window&& other) noexcept : m_window(std::exchange(other.m_window, nullptr)) {}

    Window& Window::operator=(Window&& other) noexcept
    {
        if (this != &other)
        {
            destroy();
            m_window = std::exchange(other.m_window, nullptr);
        }
        return *this;
    }

    void Window::destroy() noexcept
    {
        if (m_window)
        {
            glfwDestroyWindow(m_window);
            m_window = nullptr;
            release_glfw();
        }
    }

    bool Window::should_close() const
    {
        assert(m_window && "use of a moved-from Window");
        return glfwWindowShouldClose(m_window) == GLFW_TRUE;
    }

    void Window::poll_events()
    {
        glfwPollEvents();
    }

    void Window::swap_buffers() const
    {
        assert(m_window && "use of a moved-from Window");
        glfwSwapBuffers(m_window);
    }

    void Window::set_vsync(const bool vsync) const
    {
        assert(m_window && "use of a moved-from Window");
        // the swap interval applies to the current context
        glfwMakeContextCurrent(m_window);
        glfwSwapInterval(vsync ? 1 : 0);
    }

    Size Window::framebuffer_size() const
    {
        assert(m_window && "use of a moved-from Window");
        Size size{};
        glfwGetFramebufferSize(m_window, &size.width, &size.height);
        return size;
    }
} // namespace pel
