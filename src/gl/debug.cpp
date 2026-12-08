#include "gl/debug.hpp"

#include <glad/gl.h>

#include <cstddef>
#include <iostream>
#include <string_view>

namespace pel::gl
{
    namespace
    {
        constexpr std::string_view source_name(const GLenum source)
        {
            switch (source)
            {
            case GL_DEBUG_SOURCE_API:
                return "API";
            case GL_DEBUG_SOURCE_WINDOW_SYSTEM:
                return "window system";
            case GL_DEBUG_SOURCE_SHADER_COMPILER:
                return "shader compiler";
            case GL_DEBUG_SOURCE_THIRD_PARTY:
                return "third party";
            case GL_DEBUG_SOURCE_APPLICATION:
                return "application";
            default:
                return "other";
            }
        }

        constexpr std::string_view type_name(const GLenum type)
        {
            switch (type)
            {
            case GL_DEBUG_TYPE_ERROR:
                return "error";
            case GL_DEBUG_TYPE_DEPRECATED_BEHAVIOR:
                return "deprecated";
            case GL_DEBUG_TYPE_UNDEFINED_BEHAVIOR:
                return "undefined behavior";
            case GL_DEBUG_TYPE_PORTABILITY:
                return "portability";
            case GL_DEBUG_TYPE_PERFORMANCE:
                return "performance";
            case GL_DEBUG_TYPE_MARKER:
                return "marker";
            case GL_DEBUG_TYPE_PUSH_GROUP:
                return "push group";
            case GL_DEBUG_TYPE_POP_GROUP:
                return "pop group";
            default:
                return "other";
            }
        }

        constexpr std::string_view severity_name(const GLenum severity)
        {
            switch (severity)
            {
            case GL_DEBUG_SEVERITY_HIGH:
                return "high";
            case GL_DEBUG_SEVERITY_MEDIUM:
                return "medium";
            case GL_DEBUG_SEVERITY_LOW:
                return "low";
            case GL_DEBUG_SEVERITY_NOTIFICATION:
                return "notification";
            default:
                return "unknown";
            }
        }

        // Called by the driver: must not throw.
        void GLAD_API_PTR debug_callback(const GLenum source, const GLenum type, const GLuint id,
                                         const GLenum severity, const GLsizei length,
                                         const GLchar* message, const void* /*user_param*/) noexcept
        {
            std::string_view text{message, static_cast<std::size_t>(length)};
            while (!text.empty() && (text.back() == '\n' || text.back() == '\r'))
            {
                text.remove_suffix(1); // some drivers end messages with a newline
            }

            std::cerr << "GL [" << severity_name(severity) << "] " << type_name(type) << " ("
                      << source_name(source) << ", id " << id << "): " << text << '\n';
        }
    } // namespace

    void enable_debug_output()
    {
        GLint flags = 0;
        glGetIntegerv(GL_CONTEXT_FLAGS, &flags);
        if ((flags & GL_CONTEXT_FLAG_DEBUG_BIT) == 0)
        {
            std::cerr << "GL debug output unavailable: no debug context\n";
            return;
        }

        glEnable(GL_DEBUG_OUTPUT);
        glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS); // report on the calling thread, inside the GL call
        glDebugMessageCallback(debug_callback, nullptr);

        // Low severity is off by default: enable all, then mute notifications (too noisy).
        glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, nullptr, GL_TRUE);
        glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DEBUG_SEVERITY_NOTIFICATION, 0,
                              nullptr, GL_FALSE);
    }
} // namespace pel::gl
