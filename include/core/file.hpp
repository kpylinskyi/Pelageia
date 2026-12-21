#pragma once

#include <filesystem>
#include <string>

namespace pel
{
    // Reads the whole file byte for byte (no newline conversion).
    // Throws std::runtime_error if the file cannot be opened or read.
    [[nodiscard]] std::string read_text_file(const std::filesystem::path& path);
} // namespace pel
