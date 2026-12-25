#include "pel/gl/shader.hpp"

#include <cassert>
#include <cstddef>
#include <format>
#include <stdexcept>
#include <string>
#include <utility>

namespace pel::gl
{
    namespace
    {
        constexpr GLenum to_gl(const ShaderStage stage)
        {
            switch (stage)
            {
            case ShaderStage::VERTEX: return GL_VERTEX_SHADER;
            case ShaderStage::GEOMETRY: return GL_GEOMETRY_SHADER;
            case ShaderStage::FRAGMENT: return GL_FRAGMENT_SHADER;
            case ShaderStage::COMPUTE: return GL_COMPUTE_SHADER;
            }
            return GL_NONE;
        }

        constexpr std::string_view stage_name(const ShaderStage stage)
        {
            switch (stage)
            {
            case ShaderStage::VERTEX: return "vertex";
            case ShaderStage::GEOMETRY: return "geometry";
            case ShaderStage::FRAGMENT: return "fragment";
            case ShaderStage::COMPUTE: return "compute";
            }
            return "unknown";
        }

        // length comes from GL_INFO_LOG_LENGTH and includes the terminating '\0'.
        std::string make_log(const GLint length, const auto& fill)
        {
            if (length <= 1)
            {
                return {};
            }
            std::string log(static_cast<std::size_t>(length), '\0');
            fill(length, log.data());
            log.pop_back(); // drop the '\0'
            return log;
        }

        std::string shader_log(const GLuint id)
        {
            GLint length = 0;
            glGetShaderiv(id, GL_INFO_LOG_LENGTH, &length);
            return make_log(length, [id](const GLsizei size, GLchar* out)
                            { glGetShaderInfoLog(id, size, nullptr, out); });
        }

        std::string program_log(const GLuint id)
        {
            GLint length = 0;
            glGetProgramiv(id, GL_INFO_LOG_LENGTH, &length);
            return make_log(length, [id](const GLsizei size, GLchar* out)
                            { glGetProgramInfoLog(id, size, nullptr, out); });
        }

    } // namespace

    Shader::Shader(const ShaderStage stage, const std::string_view source,
                   const std::string_view debug_name)
        : m_id(glCreateShader(to_gl(stage)))
    {
        if (m_id == 0)
        {
            throw std::runtime_error("glCreateShader failed");
        }

        const GLchar* text = source.data();
        const auto length = static_cast<GLint>(source.size());
        glShaderSource(m_id, 1, &text, &length);
        glCompileShader(m_id);

        GLint compiled = GL_FALSE;
        glGetShaderiv(m_id, GL_COMPILE_STATUS, &compiled);
        if (!compiled)
        {
            const std::string log = shader_log(m_id);
            destroy(); // the destructor does not run when a constructor throws
            throw std::runtime_error(std::format("Compiling {} shader '{}' failed:\n{}",
                                                 stage_name(stage), debug_name, log));
        }

        glObjectLabel(GL_SHADER, m_id, static_cast<GLsizei>(debug_name.size()), debug_name.data());
    }

    Shader::~Shader()
    {
        destroy();
    }

    Shader::Shader(Shader&& other) noexcept : m_id(std::exchange(other.m_id, 0)) {}

    Shader& Shader::operator=(Shader&& other) noexcept
    {
        if (this != &other)
        {
            destroy();
            m_id = std::exchange(other.m_id, 0);
        }
        return *this;
    }

    void Shader::destroy() noexcept
    {
        if (m_id != 0)
        {
            glDeleteShader(m_id);
            m_id = 0;
        }
    }

    Program::Program(const std::span<const Shader> shaders, const std::string_view debug_name)
        : m_id(glCreateProgram())
    {
        if (m_id == 0)
        {
            throw std::runtime_error("glCreateProgram failed");
        }

        for (const auto& shader : shaders)
        {
            glAttachShader(m_id, shader.id());
        }
        glLinkProgram(m_id);
        for (const auto& shader : shaders)
        {
            glDetachShader(m_id, shader.id()); // program keeps compiled copies
        }

        GLint linked = GL_FALSE;
        glGetProgramiv(m_id, GL_LINK_STATUS, &linked);
        if (!linked)
        {
            const std::string log = program_log(m_id);
            destroy(); // the destructor does not run when a constructor throws
            throw std::runtime_error(
                std::format("Linking program '{}' failed:\n{}", debug_name, log));
        }

        glObjectLabel(GL_PROGRAM, m_id, static_cast<GLsizei>(debug_name.size()), debug_name.data());
    }

    Program::~Program()
    {
        destroy();
    }

    Program::Program(Program&& other) noexcept : m_id(std::exchange(other.m_id, 0)) {}

    Program& Program::operator=(Program&& other) noexcept
    {
        if (this != &other)
        {
            destroy();
            m_id = std::exchange(other.m_id, 0);
        }
        return *this;
    }

    void Program::use() const
    {
        assert(m_id != 0 && "Use of a moved-from Program");
        glUseProgram(m_id);
    }

    void Program::destroy() noexcept
    {
        if (m_id != 0)
        {
            glDeleteProgram(m_id);
            m_id = 0;
        }
    }

} // namespace pel::gl
