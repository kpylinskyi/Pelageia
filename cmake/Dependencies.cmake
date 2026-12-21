# Third-party dependencies
include(FetchContent)
set(FETCHCONTENT_UPDATES_DISCONNECTED ON CACHE BOOL "Skip update checks of fetched dependencies")

# Optional shared download folder; set the PEL_DEPS_DIR environment variable.
if(DEFINED ENV{PEL_DEPS_DIR})
    file(TO_CMAKE_PATH "$ENV{PEL_DEPS_DIR}" FETCHCONTENT_BASE_DIR)
endif()

# GLFW: window, input, OpenGL context
set(GLFW_BUILD_DOCS     OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL        OFF CACHE BOOL "" FORCE)

FetchContent_Declare(glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG        3.5.1
    GIT_SHALLOW    TRUE
    BINARY_DIR     ${CMAKE_BINARY_DIR}/_deps/glfw-build
    SYSTEM)
# glm: math
set(GLM_BUILD_TESTS   OFF CACHE BOOL "" FORCE)
set(GLM_BUILD_INSTALL OFF CACHE BOOL "" FORCE)

FetchContent_Declare(glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG        1.0.3
    GIT_SHALLOW    TRUE
    BINARY_DIR     ${CMAKE_BINARY_DIR}/_deps/glm-build
    SYSTEM)

# Dear ImGui: debug UI
FetchContent_Declare(imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG        v1.93.1-docking
    GIT_SHALLOW    TRUE
    BINARY_DIR     ${CMAKE_BINARY_DIR}/_deps/imgui-build)

FetchContent_MakeAvailable(glfw glm imgui)

# ImGui has no CMakeLists, define its library target ourselves.
add_library(imgui STATIC
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp)

target_include_directories(imgui SYSTEM PUBLIC
    ${imgui_SOURCE_DIR}
    ${imgui_SOURCE_DIR}/backends)

target_compile_definitions(imgui PUBLIC GLFW_INCLUDE_NONE)
target_link_libraries(imgui PUBLIC glfw)

# spdlog: async logger
FetchContent_Declare(spdlog
    GIT_REPOSITORY https://github.com/gabime/spdlog.git
    GIT_TAG        v1.17.0
    GIT_SHALLOW    TRUE
    BINARY_DIR     ${CMAKE_BINARY_DIR}/_deps/spdlog-build
    SYSTEM)
FetchContent_MakeAvailable(spdlog)
