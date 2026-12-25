#include "pel/gl/buffer.hpp"

#include <stdexcept>
#include <utility>

namespace pel::gl
{
    Buffer::Buffer(const BufferDesc& desc) : m_size(desc.data.size())
    {
        if (desc.data.empty())
        {
            throw std::invalid_argument("Buffer needs initial data: immutable storage of size 0");
        }

        glCreateBuffers(1, &m_id);
        if (m_id == 0)
        {
            throw std::runtime_error("glCreateBuffers failed");
        }

        // Immutable storage: size and flags can never change; contents only if flags allow it.
        glNamedBufferStorage(m_id, static_cast<GLsizeiptr>(m_size), desc.data.data(), desc.flags);

        glObjectLabel(GL_BUFFER, m_id, static_cast<GLsizei>(desc.debug_name.size()),
                      desc.debug_name.data());
    }

    Buffer::~Buffer()
    {
        destroy();
    }

    Buffer::Buffer(Buffer&& other) noexcept
        : m_id(std::exchange(other.m_id, 0)), m_size(std::exchange(other.m_size, 0))
    {
    }

    Buffer& Buffer::operator=(Buffer&& other) noexcept
    {
        if (this != &other)
        {
            destroy();
            m_id = std::exchange(other.m_id, 0);
            m_size = std::exchange(other.m_size, 0);
        }

        return *this;
    }

    void Buffer::destroy() noexcept
    {
        if (m_id != 0)
        {
            glDeleteBuffers(1, &m_id);
            m_id = 0;
            m_size = 0;
        }
    }
} // namespace pel::gl
