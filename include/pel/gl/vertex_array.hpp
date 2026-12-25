#pragma once

/// @file
/// @brief Vertex arrays: the input format of the vertex shader.

#include "pel/gl/buffer.hpp"

#include <glad/gl.h>

#include <span>
#include <string_view>

namespace pel::gl
{
    /// @brief One input of the vertex shader, for example a position or a color.
    struct VertexAttribute
    {
        GLuint location = 0;    ///< The value N in layout(location = N) in the vertex shader.
        GLint components = 0;   ///< The number of values, from 1 to 4. A vec3 has 3.
        GLenum type = GL_FLOAT; ///< The type of each value, for example GL_FLOAT.
        GLuint offset = 0;      ///< The distance in bytes from the start of the vertex.
    };

    /// @brief The settings for a new vertex array.
    struct VertexArrayDesc
    {
        std::span<const VertexAttribute> attributes; ///< The inputs of the vertex shader.
        std::string_view debug_name;                 ///< The name that debug tools show.
    };

    /// @brief Tells the vertex shader how to read vertices from buffers.
    ///
    /// A vertex array does not keep vertex data. It keeps the format of the vertices
    /// and the names of the buffers. All attributes read from one vertex buffer.
    class VertexArray
    {
    public:
        /// @brief Creates the vertex array and sets the format of the attributes.
        /// @param desc The settings for the vertex array.
        /// @throws std::runtime_error If OpenGL does not create the vertex array.
        explicit VertexArray(const VertexArrayDesc& desc);

        /// @brief Deletes the vertex array.
        ~VertexArray();

        /// @name Ownership
        /// One vertex array is one OpenGL object. You can move a vertex array.
        /// You cannot copy a vertex array.
        /// @{
        VertexArray(const VertexArray&) = delete;
        VertexArray& operator=(const VertexArray&) = delete;
        /// @brief Takes the vertex array from other.
        /// @param other The vertex array to move. After the move, it owns no object.
        VertexArray(VertexArray&& other) noexcept;
        /// @brief Deletes the current vertex array and takes the vertex array from other.
        /// @param other The vertex array to move. After the move, it owns no object.
        /// @return This vertex array.
        VertexArray& operator=(VertexArray&& other) noexcept;
        /// @}

        /// @brief Sets the buffer that contains the vertices.
        ///
        /// The vertex array does not own the buffer. Keep the buffer alive while you use
        /// the vertex array.
        /// @param buffer The buffer with the vertex data.
        /// @param stride The size of one vertex in bytes, usually sizeof(Vertex).
        void set_vertex_buffer(const Buffer& buffer, GLsizei stride) const;

        /// @brief Sets the buffer that contains the indices for glDrawElements.
        ///
        /// The vertex array does not own the buffer. Keep the buffer alive while you use
        /// the vertex array.
        /// @param buffer The buffer with the indices.
        void set_index_buffer(const Buffer& buffer) const;

        /// @brief Makes this vertex array the current vertex array for the next draw calls.
        void bind() const;

        /// @brief Gets the OpenGL name of the vertex array.
        /// @return The name, or 0 after a move.
        [[nodiscard]] GLuint id() const { return m_id; }

    private:
        void destroy() noexcept;

        GLuint m_id = 0;
    };
} // namespace pel::gl
