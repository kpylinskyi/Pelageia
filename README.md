# Pelageia

A GPU-driven renderer in OpenGL 4.6.

## Build

Requirements: CMake 3.24+, a C++20 compiler (MSVC, MinGW or Clang), git, a GPU with OpenGL 4.6.
Runs on Windows and Linux; macOS is not supported (Apple's OpenGL stops at 4.1).
Dependencies (GLFW, glm, Dear ImGui) are downloaded automatically on the first configure.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
```

The executable is `build/Pelageia` with single-config generators (Ninja, Makefiles),
or `build/Debug/Pelageia.exe` with Visual Studio, which ignores `CMAKE_BUILD_TYPE`
and takes the configuration from `--config`.

## Dependencies

| Library | Version | Purpose |
|---|---|---|
| [GLFW](https://github.com/glfw/glfw) | 3.5.1 | window, input, OpenGL context |
| [glad](https://gen.glad.sh) | 2.0.8 | OpenGL 4.6 core loader (in `external/glad`) |
| [glm](https://github.com/g-truc/glm) | 1.0.3 | math |
| [Dear ImGui](https://github.com/ocornut/imgui) | 1.93.1 (docking) | debug UI |
