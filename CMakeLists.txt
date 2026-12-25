cmake_minimum_required(VERSION 3.25)
project(Pelageia
    VERSION 0.1.0
    DESCRIPTION "GPU-driven renderer in OpenGL 4.6"
    LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
list(APPEND CMAKE_MODULE_PATH ${PROJECT_SOURCE_DIR}/cmake)

include(Dependencies)
include(CompilerWarnings)

# glad (OpenGL 4.6 core loader)
add_subdirectory(external/glad)

add_executable(Pelageia)

target_sources(Pelageia PRIVATE
    src/main.cpp
    src/app/window.cpp
    src/core/file.cpp
    src/core/logging.cpp
    src/core/paths.cpp
    src/gl/buffer.cpp
    src/gl/debug.cpp
    src/gl/shader.cpp
    src/gl/vertex_array.cpp
)

target_include_directories(Pelageia PRIVATE ${PROJECT_SOURCE_DIR}/include)

target_link_libraries(Pelageia PRIVATE glad glfw glm::glm imgui spdlog::spdlog)

target_compile_definitions(Pelageia PRIVATE
    GLFW_INCLUDE_NONE # glad provides the GL headers
    # Debug reads shaders from the source tree; other configs from the copy next to the executable.
    PEL_SHADER_DIR="$<IF:$<CONFIG:Debug>,${PROJECT_SOURCE_DIR}/shaders,shaders>"
)

# Copy shaders next to the executable on every build.
add_custom_target(PelageiaShaders
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${PROJECT_SOURCE_DIR}/shaders $<TARGET_FILE_DIR:Pelageia>/shaders)
add_dependencies(Pelageia PelageiaShaders)

pel_enable_warnings(Pelageia)

option(PEL_CLANG_TIDY "Run clang-tidy on Pelageia sources while compiling" OFF)
if(PEL_CLANG_TIDY)
    # Look in CLion's bundled clang tools and the default LLVM install.
    cmake_path(GET CMAKE_CXX_COMPILER PARENT_PATH _compiler_dir)
    find_program(PEL_CLANG_TIDY_EXE NAMES clang-tidy REQUIRED
        HINTS "${_compiler_dir}/../../clang/win/x64/bin"
              "$ENV{ProgramFiles}/LLVM/bin")
    set_target_properties(Pelageia PROPERTIES CXX_CLANG_TIDY "${PEL_CLANG_TIDY_EXE}")
endif()

# MinGW workaround: link libgcc and libstdc++ statically, so Pelageia.exe also runs outside CLion.
if(MINGW)
    target_link_options(Pelageia PRIVATE -static-libgcc -static-libstdc++)

    cmake_path(GET CMAKE_CXX_COMPILER PARENT_PATH _mingw_bin)
    if(EXISTS "${_mingw_bin}/libwinpthread-1.dll")
        add_custom_command(TARGET Pelageia POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${_mingw_bin}/libwinpthread-1.dll" "$<TARGET_FILE_DIR:Pelageia>")
    endif()
endif()
