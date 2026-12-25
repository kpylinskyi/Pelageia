#pragma once

/// @file
/// @brief Functions that find the folders of the application.

#include <filesystem>

namespace pel
{
    /// @brief Gets the folder of the executable file.
    /// @return The absolute path of the folder.
    /// @throws std::runtime_error If the operating system does not give the path.
    std::filesystem::path executable_dir();

    /// @brief Gets the folder of the shader files.
    ///
    /// In a Debug build, this is the shaders folder in the source tree.
    /// Thus you can change a shader without a new build.
    /// In other builds, this is the shaders folder next to the executable.
    /// @return The path of the shader folder.
    std::filesystem::path shader_dir();
} // namespace pel
