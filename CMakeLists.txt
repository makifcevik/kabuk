cmake_minimum_required(VERSION 3.15)

project(Kabuk VERSION 1.0.0 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# Strict warnings: all common warnings + treat as errors
add_compile_options(-Wall -Wextra -Wpedantic)

# Sanitizers: detect memory errors and undefined behavior
# Note: -g preserves debug info, -fno-omit-frame-pointer makes stack traces readable
add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer -g)
add_link_options(-fsanitize=address,undefined)

add_subdirectory(src)