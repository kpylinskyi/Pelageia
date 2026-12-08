# Enable compile warnings
function(pel_enable_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /permissive- /utf-8)
    else()
        target_compile_options(${target} PRIVATE
                -Wall -Wextra -Wpedantic
                -Wshadow -Wnon-virtual-dtor -Wold-style-cast
                -Woverloaded-virtual -Wnull-dereference
                -Wconversion -Wsign-conversion)
    endif()
endfunction()
