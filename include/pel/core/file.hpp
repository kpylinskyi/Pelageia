#pragma once

/// @file
/// @brief Functions that read files.

#include <filesystem>
#include <string>

namespace pel
{
    /// @brief Reads all of a file into a string.
    ///
    /// The function reads the bytes as they are. It does not change line endings.
    /// @param path The path of the file.
    /// @return The contents of the file.
    /// @throws std::runtime_error If the file does not open or the read fails.
    [[nodiscard]] std::string read_text_file(const std::filesystem::path& path);
} // namespace pel
