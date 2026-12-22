#pragma once

#include <glad/gl.h>

#include <cstdint>
#include <span>
#include <string_view>

namespace pel::gl
{
    enum class ShaderStage : std::uint8_t
    {
        VERTEX,
        GEOMETRY,
        FRAGMENT,
        COMPUTE,
    };

    class Shader
    {
    public:
        Shader(ShaderStage stage, std::string_view source, std::string_view debug_name);
        ~Shader();

        // One shader = one GL object
        Shader(const Shader&) = delete;
        Shader& operator=(const Shader&) = delete;

        // Allow only moving.
        Shader(Shader&& other) noexcept;
        Shader& operator=(Shader&& other) noexcept;

        [[nodiscard]] GLuint id() const { return m_id; }

    private:
        void destroy() noexcept;

        GLuint m_id = 0;
    };

    class Program
    {
    public:
        Program(std::span<const Shader> shaders, std::string_view debug_name);
        ~Program();

        // One program = one GL object
        Program(const Program&) = delete;
        Program& operator=(const Program&) = delete;

        // Allow only moving.
        Program(Program&& other) noexcept;
        Program& operator=(Program&& other) noexcept;

        void use() const;

        [[nodiscard]] GLuint id() const { return m_id; }

    private:
        void destroy() noexcept;

        GLuint m_id = 0;
    };
} // namespace pel::gl
