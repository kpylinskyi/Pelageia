#pragma once

namespace pel
{

#ifdef NDEBUG
    inline constexpr bool debug_build = false;
#else
    inline constexpr bool debug_build = true;
#endif

} // namespace pel
