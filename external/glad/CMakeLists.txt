# glad 2: OpenGL 4.6 core loader, generated at https://gen.glad.sh
add_library(glad STATIC src/gl.c)
target_include_directories(glad SYSTEM PUBLIC include)
