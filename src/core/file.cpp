#include "pel/core/file.hpp"

#include <cstddef>
#include <fstream>
#include <ios>
#include <stdexcept>
#include <string>

namespace pel
{
    std::string read_text_file(const std::filesystem::path& path)
    {
        // Open at the end (ate) so tellg() gives the size; read everything in one call.
        std::ifstream file{path, std::ios::binary | std::ios::ate};
        if (!file)
        {
            throw std::runtime_error{"Could not open file: " + path.string()};
        }

        const std::streamsize size = file.tellg();
        if (size < 0)
        {
            throw std::runtime_error{"Could not read file: " + path.string()};
        }

        std::string content(static_cast<std::size_t>(size), '\0');
        file.seekg(0);
        if (!file.read(content.data(), size))
        {
            throw std::runtime_error{"Could not read file: " + path.string()};
        }

        return content;
    }
} // namespace pel
