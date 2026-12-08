#include "core/paths.hpp"

#include <stdexcept>
#include <string>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif

namespace pel
{
    std::filesystem::path executable_dir()
    {
#ifdef _WIN32
        std::wstring buffer(MAX_PATH, L'\0');
        while (true)
        {
            const DWORD size =
                GetModuleFileNameW(nullptr, buffer.data(), static_cast<DWORD>(buffer.size()));
            if (size == 0)
            {
                throw std::runtime_error("GetModuleFileNameW failed");
            }
            if (size < buffer.size())
            {
                buffer.resize(size);
                break;
            }
            buffer.resize(buffer.size() * 2);
        }
        return std::filesystem::path{buffer}.parent_path();
#else
        return std::filesystem::read_symlink("/proc/self/exe").parent_path();
#endif
    }

    std::filesystem::path shader_dir()
    {
        const std::filesystem::path dir{PEL_SHADER_DIR};
        return dir.is_absolute() ? dir : executable_dir() / dir;
    }
} // namespace pel
