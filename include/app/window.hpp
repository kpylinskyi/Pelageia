#ifndef PEL_WINDOW_H
#define PEL_WINDOW_H

#include <string_view>

struct GLFWwindow; // forward declaration

namespace pel
{
    struct Size
    {
        int width = 0;
        int height = 0;
    };

    struct WindowDesc {
        Size size = {.width = 1280, .height = 720};
        std::string_view title = "Pelageia";
        bool vsync = true;
        bool debug_context = false;
    };

    class Window {
    public:
        explicit Window(WindowDesc desc);
        ~Window();

        // Only one window allowed
        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;
        Window(Window&&) = delete;
        Window& operator=(Window&&) = delete;

        [[nodiscard]] bool should_close() const;
        void poll_events();
        void swap_buffer();
        void set_vsync(bool vsync);

        [[nodiscard]] Size framebuffer_size() const;
        [[nodiscard]] GLFWwindow* handle() const { return m_window; };

    private:
        GLFWwindow* m_window = nullptr;
    };

} // namespace pel

#endif // PEL_WINDOW_H