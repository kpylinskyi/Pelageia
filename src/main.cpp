#include <cstdio>
#include <span>
#include <string_view>


int main(const int argc, char* argv[])
{
    for (const std::string_view arg : std::span(argv, static_cast<std::size_t>(argc)).subspan(1)) {
        std::printf("arg: %.*s\n", static_cast<int>(arg.size()), arg.data());
    }

    return 0;
}
