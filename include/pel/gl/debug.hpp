#pragma once

/// @file
/// @brief OpenGL debug messages.

namespace pel::gl
{
    /// @brief Sends the OpenGL debug messages to the log.
    ///
    /// The context must be a debug context. If it is not, this function writes a warning
    /// and does nothing more. The function does not send notification messages.
    void enable_debug_output();
} // namespace pel::gl
