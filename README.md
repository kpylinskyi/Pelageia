# Pelageia

A GPU-driven renderer in OpenGL 4.6.

[![CI](https://github.com/kpylinskyi/Pelageia/actions/workflows/ci.yml/badge.svg?branch=master)](https://github.com/kpylinskyi/Pelageia/actions/workflows/ci.yml)
[![Docs](https://github.com/kpylinskyi/Pelageia/actions/workflows/docs.yml/badge.svg?branch=master)](https://kpylinskyi.github.io/Pelageia/)

## Build

Requirements: CMake 3.25+, Ninja, a C++20 compiler (MSVC, MinGW or Clang), git, a GPU with OpenGL 4.6.
Runs on Windows and Linux; macOS is not supported (Apple's OpenGL stops at 4.1).
Dependencies (GLFW, glm, Dear ImGui, spdlog) are downloaded automatically on the first configure.

```sh
cmake --preset debug
cmake --build --preset debug
```

Configure presets: `debug`, `release`, `relwithdebinfo` (optimized, with symbols for profiling)
and `tidy` (debug build that also runs clang-tidy); build presets: `debug`, `release`, `profiling`, `tidy`.
Each builds into `build/<configure preset>/`, e.g. `build/debug/Pelageia`.
With MSVC, run these from a Developer Command Prompt so Ninja finds `cl.exe`.
Configure the `debug` preset once before opening the project in Zed or VS Code: clangd reads
`build/debug/compile_commands.json` (see `.clangd`).

## Documentation

The API reference is at **<https://kpylinskyi.github.io/Pelageia/>**.
It is updated on each push to `master`.

To make it locally, install [Doxygen](https://www.doxygen.nl) and run `doxygen` in the project root.
Then open `build/docs/html/index.html`.

## Dependencies

| Library | Version | Purpose |
|---|---|---|
| [GLFW](https://github.com/glfw/glfw) | 3.5.1 | window, input, OpenGL context |
| [glad](https://gen.glad.sh) | 2.0.8 | OpenGL 4.6 core loader (in `external/glad`) |
| [glm](https://github.com/g-truc/glm) | 1.0.3 | math |
| [Dear ImGui](https://github.com/ocornut/imgui) | 1.93.1 (docking) | debug UI |
| [spdlog](https://github.com/gabime/spdlog) | 1.17.0 | async logging |
