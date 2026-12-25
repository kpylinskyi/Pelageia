#pragma once

/// @file
/// @brief The application window and its OpenGL context.

#include <string_view>

struct GLFWwindow;

namespace pel
{
    /// @brief A size in pixels.
    struct Size
    {
        int width = 0;  ///< The width in pixels.
        int height = 0; ///< The height in pixels.
    };

    /// @brief The settings for a new window.
    struct WindowDesc
    {
        Size size = {.width = 1280, .height = 720}; ///< The size of the window area in pixels.
        std::string_view title = "Pelageia";        ///< The text in the title bar.
        bool vsync = true;          ///< If true, the buffer swap waits for the display refresh.
        bool debug_context = false; ///< If true, the OpenGL context sends debug messages.
    };

    /// @brief A window with an OpenGL 4.6 core context.
    ///
    /// The constructor creates the window, makes its context current and loads OpenGL.
    /// The first window starts GLFW. The last window stops GLFW.
    /// Use this class only on the main thread.
    class Window
    {
    public:
        /// @brief Creates the window and its OpenGL context.
        /// @param desc The settings for the window.
        /// @throws std::runtime_error If GLFW, the window or OpenGL does not start.
        explicit Window(const WindowDesc& desc);

        /// @brief Destroys the window. If it is the last window, GLFW stops.
        ~Window();

        /// @name Ownership
        /// One window is one operating system resource. You can move a window.
        /// You cannot copy a window.
        /// @{
        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;
        /// @brief Takes the window from other.
        /// @param other The window to move. After the move, it owns no object.
        Window(Window&& other) noexcept;
        /// @brief Deletes the current window and takes the window from other.
        /// @param other The window to move. After the move, it owns no object.
        /// @return This window.
        Window& operator=(Window&& other) noexcept;
        /// @}

        /// @brief Tells if the user closed the window.
        /// @return True if the user closed the window.
        [[nodiscard]] bool should_close() const;

        /// @brief Processes the events of all windows, for example keys and resizes.
        ///
        /// Call this function one time for each frame.
        static void poll_events();

        /// @brief Shows the frame: the back buffer becomes the front buffer.
        void swap_buffers() const;

        /// @brief Sets the vertical synchronization.
        ///
        /// This function also makes the context of this window current.
        /// @param vsync If true, the buffer swap waits for the display refresh.
        void set_vsync(bool vsync) const;

        /// @brief Gets the size of the framebuffer.
        ///
        /// On high-DPI displays, this size can be different from the window size.
        /// @return The size of the framebuffer in pixels.
        [[nodiscard]] Size framebuffer_size() const;

        /// @brief Gets the GLFW window.
        /// @return The GLFW window, or nullptr after a move.
        [[nodiscard]] GLFWwindow* handle() const { return m_window; }

    private:
        void destroy() noexcept;

        GLFWwindow* m_window = nullptr;
    };
} // namespace pel
