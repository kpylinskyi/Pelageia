#pragma once

#include <filesystem>

namespace pel
{
    std::filesystem::path executable_dir();

    // Debug: the source tree - shaders can be edited without rebuilding.
    // Other: next to the executable.
    std::filesystem::path shader_dir();
} // namespace pel
