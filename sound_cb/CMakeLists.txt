cmake_minimum_required(VERSION 3.15)
project(sound_cb_project CXX)
set(CMAKE_CXX_STANDARD 20)

find_package(SDL3 CONFIG REQUIRED)
find_package(SDL3_image CONFIG REQUIRED)

add_executable(sound_cb sound_cb.cpp framerate.cpp sound.cpp)

target_compile_options(sound_cb PRIVATE -Wall -Wpedantic)

### Uncomment these two lines on Linux for address sanitizer.
### This helps you identify the sources of segmentation faults.
### May not work outside Linux.

#target_compile_options(sound_cb PRIVATE -g -fsanitize=address)
#target_link_options(sound_cb PRIVATE -fsanitize=address)

target_link_libraries(sound_cb PRIVATE
    SDL3_image::SDL3_image
    SDL3::SDL3
)