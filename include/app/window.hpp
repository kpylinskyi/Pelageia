#pragma once

#include <string_view>

struct GLFWwindow; // forward declaration

namespace pel
{
    struct Size
    {
        int width = 0;
        int height = 0;
    };

    struct WindowDesc
    {
        Size size = {.width = 1280, .height = 720};
        std::string_view title = "Pelageia";
        bool vsync = true;
        bool debug_context = false;
    };

    class Window
    {
    public:
        explicit Window(const WindowDesc& desc);
        ~Window();

        // One window = one OS resource: allow only moving.
        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;
        Window(Window&& other) noexcept;
        Window& operator=(Window&& other) noexcept;

        [[nodiscard]] bool should_close() const;
        static void poll_events();
        void swap_buffers() const;
        void set_vsync(bool vsync) const; // makes this window's context current

        [[nodiscard]] Size framebuffer_size() const;
        [[nodiscard]] GLFWwindow* handle() const
        {
            return m_window;
        }

    private:
        void destroy() noexcept;

        GLFWwindow* m_window = nullptr;
    };

} // namespace pel
