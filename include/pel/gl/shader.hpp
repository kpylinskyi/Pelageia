#pragma once

/// @file
/// @brief Shaders and shader programs.

#include <glad/gl.h>

#include <cstdint>
#include <span>
#include <string_view>

namespace pel::gl
{
    /// @brief The stage of the pipeline that a shader is for.
    enum class ShaderStage : std::uint8_t
    {
        VERTEX,   ///< Runs one time for each vertex.
        GEOMETRY, ///< Runs one time for each primitive.
        FRAGMENT, ///< Runs one time for each fragment.
        COMPUTE,  ///< Runs outside the graphics pipeline.
    };

    /// @brief One compiled shader stage.
    class Shader
    {
    public:
        /// @brief Compiles the shader.
        /// @param stage The stage of the shader.
        /// @param source The GLSL source code. It does not need a terminating null character.
        /// @param debug_name The name that error messages and debug tools show.
        /// @throws std::runtime_error If OpenGL does not create the shader or the compilation
        ///         fails. The message contains the log of the driver.
        Shader(ShaderStage stage, std::string_view source, std::string_view debug_name);

        /// @brief Deletes the shader.
        ~Shader();

        /// @name Ownership
        /// One shader is one OpenGL object. You can move a shader.
        /// You cannot copy a shader.
        /// @{
        Shader(const Shader&) = delete;
        Shader& operator=(const Shader&) = delete;
        /// @brief Takes the shader from other.
        /// @param other The shader to move. After the move, it owns no object.
        Shader(Shader&& other) noexcept;
        /// @brief Deletes the current shader and takes the shader from other.
        /// @param other The shader to move. After the move, it owns no object.
        /// @return This shader.
        Shader& operator=(Shader&& other) noexcept;

        /// @}

        /// @brief Gets the OpenGL name of the shader.
        /// @return The name, or 0 after a move.
        [[nodiscard]] GLuint id() const { return m_id; }

    private:
        void destroy() noexcept;

        GLuint m_id = 0;
    };

    /// @brief Shader stages that are linked into one program.
    ///
    /// The program keeps a copy of the compiled code. Thus you can delete the shaders
    /// after the program is created.
    class Program
    {
    public:
        /// @brief Links the shaders into a program.
        /// @param shaders The compiled shaders, one for each stage.
        /// @param debug_name The name that error messages and debug tools show.
        /// @throws std::runtime_error If OpenGL does not create the program or the link
        ///         fails. The message contains the log of the driver.
        Program(std::span<const Shader> shaders, std::string_view debug_name);

        /// @brief Deletes the program.
        ~Program();

        /// @name Ownership
        /// One program is one OpenGL object. You can move a program.
        /// You cannot copy a program.
        /// @{
        Program(const Program&) = delete;
        Program& operator=(const Program&) = delete;
        /// @brief Takes the program from other.
        /// @param other The program to move. After the move, it owns no object.
        Program(Program&& other) noexcept;
        /// @brief Deletes the current program and takes the program from other.
        /// @param other The program to move. After the move, it owns no object.
        /// @return This program.
        Program& operator=(Program&& other) noexcept;
        /// @}

        /// @brief Makes this program the current program for the next draw calls.
        void use() const;

        /// @brief Gets the OpenGL name of the program.
        /// @return The name, or 0 after a move.
        [[nodiscard]] GLuint id() const { return m_id; }

    private:
        void destroy() noexcept;

        GLuint m_id = 0;
    };
} // namespace pel::gl
