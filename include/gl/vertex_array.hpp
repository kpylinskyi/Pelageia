#pragma once

#include "gl/buffer.hpp"

#include <glad/gl.h>

#include <span>
#include <string_view>

namespace pel::gl
{
    struct VertexAttribute
    {
        GLuint location = 0;  // layout(location = N) in the vertex shader
        GLint components = 0; // 1 to 4; 2 for vec2, 3 for vec3
        GLenum type = GL_FLOAT;
        GLuint offset = 0; // bytes from start
    };

    struct VertexArrayDesc
    {
        std::span<const VertexAttribute> attributes;
        std::string_view debug_name;
    };

    // Describes how the vertex shader reads vertices. Holds no vertex data itself.
    class VertexArray
    {
    public:
        explicit VertexArray(const VertexArrayDesc& desc);
        ~VertexArray();

        // One vertex array - One GL object
        VertexArray(const VertexArray&) = delete;
        VertexArray& operator=(const VertexArray&) = delete;

        // Allow only moving
        VertexArray(VertexArray&& other) noexcept;
        VertexArray& operator=(VertexArray&& other) noexcept;

        void set_vertex_buffer(const Buffer& buffer, GLsizei stride) const;
        void set_index_buffer(const Buffer& buffer) const;
        void bind() const;

        [[nodiscard]] GLuint id() const { return m_id; }

    private:
        void destroy() noexcept;

        GLuint m_id = 0;
    };
} // namespace pel::gl
