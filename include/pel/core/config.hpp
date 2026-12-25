#pragma once

/// @file
/// @brief Settings that the build type sets at compile time.

namespace pel
{
    /// @brief True in a Debug build. False in other builds.
#ifdef NDEBUG
    inline constexpr bool debug_build = false;
#else
    inline constexpr bool debug_build = true;
#endif
} // namespace pel
