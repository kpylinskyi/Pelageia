#pragma once

#include <glad/gl.h>

#include <cstddef>
#include <span>
#include <string_view>

namespace pel::gl
{
    struct BufferDesc
    {
        std::span<const std::byte> data;
        GLbitfield flags = 0; // e.g. GL_DYNAMIC_STORAGE_BIT to allow updates
        std::string_view debug_name;
    };

    // GPU memory with immutable storage: size and flags are fixed at creation.
    class Buffer
    {
    public:
        explicit Buffer(const BufferDesc& desc);
        ~Buffer();

        // One buffer - One GL object
        Buffer(const Buffer&) = delete;
        Buffer& operator=(const Buffer&) = delete;

        // Allow only move
        Buffer(Buffer&& other) noexcept;
        Buffer& operator=(Buffer&& other) noexcept;

        [[nodiscard]] GLuint id() const { return m_id; }

        [[nodiscard]] std::size_t size() const { return m_size; }

    private:
        void destroy() noexcept;

        GLuint m_id = 0;
        std::size_t m_size = 0;
    };
} // namespace pel::gl
