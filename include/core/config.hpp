#ifndef PELAGEIA_CONFIG_HPP
#define PELAGEIA_CONFIG_HPP

namespace pel {

#ifdef NDEBUG
    inline constexpr bool debug_build = false;
#else
    inline constexpr bool debug_build = true;
#endif

} // namespace pel

#endif //PELAGEIA_CONFIG_HPP
