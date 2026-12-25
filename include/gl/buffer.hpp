#pragma once

/// @file
/// @brief GPU memory buffers.

#include <glad/gl.h>

#include <cstddef>
#include <span>
#include <string_view>

namespace pel::gl
{
    /// @brief The settings for a new buffer.
    struct BufferDesc
    {
        /// The first contents of the buffer. Its size is the size of the buffer.
        std::span<const std::byte> data;

        /// The storage flags, for example GL_DYNAMIC_STORAGE_BIT to permit updates.
        GLbitfield flags = 0;

        /// The name that debug tools show, for example RenderDoc.
        std::string_view debug_name;
    };

    /// @brief GPU memory with immutable storage.
    ///
    /// The size and the flags do not change after the buffer is created.
    /// The contents can change only if the flags permit it.
    class Buffer
    {
    public:
        /// @brief Creates the buffer and copies the data into it.
        /// @param desc The settings for the buffer.
        /// @throws std::invalid_argument If desc.data is empty.
        /// @throws std::runtime_error If OpenGL does not create the buffer.
        explicit Buffer(const BufferDesc& desc);

        /// @brief Deletes the buffer.
        ~Buffer();

        /// @name Ownership
        /// One buffer is one OpenGL object. You can move a buffer.
        /// You cannot copy a buffer.
        /// @{
        Buffer(const Buffer&) = delete;
        Buffer& operator=(const Buffer&) = delete;
        /// @brief Takes the buffer from other.
        /// @param other The buffer to move. After the move, it owns no object.
        Buffer(Buffer&& other) noexcept;
        /// @brief Deletes the current buffer and takes the buffer from other.
        /// @param other The buffer to move. After the move, it owns no object.
        /// @return This buffer.
        Buffer& operator=(Buffer&& other) noexcept;

        /// @}

        /// @brief Gets the OpenGL name of the buffer.
        /// @return The name, or 0 after a move.
        [[nodiscard]] GLuint id() const { return m_id; }

        /// @brief Gets the size of the buffer.
        /// @return The size in bytes, or 0 after a move.
        [[nodiscard]] std::size_t size() const { return m_size; }

    private:
        void destroy() noexcept;

        GLuint m_id = 0;
        std::size_t m_size = 0;
    };
} // namespace pel::gl
