cmake_minimum_required(VERSION 3.15)
project(framework_project CXX C)
set(CMAKE_CXX_STANDARD 20)

find_package(SDL3 CONFIG REQUIRED)
find_package(SDL3_image CONFIG REQUIRED)

set(SOURCES 
    main.cpp
    framerate.cpp
    framework.cpp
    splash.cpp
)

add_executable(framework ${SOURCES})

target_compile_options(framework PRIVATE -Wall -Wpedantic)

### Uncomment these two lines on Linux for address sanitizer.
### This helps you identify the sources of segmentation faults.
### May not work outside Linux.

#target_compile_options(framework PRIVATE -g -fsanitize=address)
#target_link_options(framework PRIVATE -fsanitize=address)

target_link_libraries(framework PRIVATE
    SDL3_image::SDL3_image
    SDL3::SDL3
)