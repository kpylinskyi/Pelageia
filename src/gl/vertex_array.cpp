#include "pel/gl/vertex_array.hpp"

#include <cassert>
#include <stdexcept>
#include <utility>

namespace pel::gl
{
    namespace
    {
        // All attributes read from one buffer for now: vertex buffer binding point 0.
        constexpr GLuint vertex_binding = 0;
    } // namespace

    VertexArray::VertexArray(const VertexArrayDesc& desc)
    {
        glCreateVertexArrays(1, &m_id);
        if (m_id == 0)
        {
            throw std::runtime_error("glCreateVertexArrays failed");
        }

        for (const auto& [location, components, type, offset] : desc.attributes)
        {
            glEnableVertexArrayAttrib(m_id, location);
            glVertexArrayAttribFormat(m_id, location, components, type, GL_FALSE, offset);
            glVertexArrayAttribBinding(m_id, location, vertex_binding);
        }

        glObjectLabel(GL_VERTEX_ARRAY, m_id, static_cast<GLsizei>(desc.debug_name.size()),
                      desc.debug_name.data());
    }

    VertexArray::~VertexArray()
    {
        destroy();
    }

    VertexArray::VertexArray(VertexArray&& other) noexcept : m_id(std::exchange(other.m_id, 0)) {}

    VertexArray& VertexArray::operator=(VertexArray&& other) noexcept
    {
        if (this != &other)
        {
            destroy();
            m_id = std::exchange(other.m_id, 0);
        }

        return *this;
    }

    void VertexArray::set_vertex_buffer(const Buffer& buffer, const GLsizei stride) const
    {
        assert(m_id != 0 && "use of a moved-from VertexArray");
        glVertexArrayVertexBuffer(m_id, vertex_binding, buffer.id(), 0, stride);
    }

    void VertexArray::set_index_buffer(const Buffer& buffer) const
    {
        assert(m_id != 0 && "use of a moved-from VertexArray");
        glVertexArrayElementBuffer(m_id, buffer.id());
    }

    void VertexArray::bind() const
    {
        assert(m_id != 0 && "use of a moved-from VertexArray");
        glBindVertexArray(m_id);
    }

    void VertexArray::destroy() noexcept
    {
        if (m_id != 0)
        {
            glDeleteVertexArrays(1, &m_id);
            m_id = 0;
        }
    }
} // namespace pel::gl
