cmake_minimum_required(VERSION 3.24)
project(Pelageia
        VERSION 0.1.0
        DESCRIPTION "GPU-driven renderer in OpenGL 4.6"
        LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
list(APPEND CMAKE_MODULE_PATH ${PROJECT_SOURCE_DIR}/cmake)

# fetch dependencies
include(Dependencies)
# enable compiler warnings
include(CompilerWarnings)

# glad (OpenGL 4.6 core loader)
add_subdirectory(external/glad)

add_executable(Pelageia)

target_sources(Pelageia PRIVATE
        src/main.cpp
        src/app/window.cpp
        src/gl/shader.cpp
)

target_include_directories(Pelageia PRIVATE
        ${PROJECT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}/src
)

target_link_libraries(Pelageia PRIVATE glad glfw glm::glm imgui)

target_compile_definitions(Pelageia PRIVATE
        GLFW_INCLUDE_NONE                                   # glad provides the GL headers
        PEL_SHADER_DIR="${PROJECT_SOURCE_DIR}/shaders"      # shaders are read from the source tree
)

pel_enable_warnings(Pelageia)

# MinGW workaround: link libgcc and libstdc++ statically, so Pelageia.exe also runs outside CLion.
if(MINGW)
    target_link_options(Pelageia PRIVATE -static-libgcc -static-libstdc++)

    get_filename_component(_mingw_bin "${CMAKE_CXX_COMPILER}" DIRECTORY)
    if(EXISTS "${_mingw_bin}/libwinpthread-1.dll")
        add_custom_command(TARGET Pelageia POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                        "${_mingw_bin}/libwinpthread-1.dll" "$<TARGET_FILE_DIR:Pelageia>")
    endif()
endif()
