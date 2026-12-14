cmake_minimum_required(VERSION 3.15)
project(framework_project CXX C)
set(CMAKE_CXX_STANDARD 20)

include(FetchContent)

find_package(SDL3 CONFIG REQUIRED)
find_package(SDL3_image CONFIG REQUIRED)

add_executable(generator generator.cpp)
set_property(TARGET generator PROPERTY RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/temp")

set(ASSET_OUTPUT_HEADER "${CMAKE_CURRENT_BINARY_DIR}/assets.h")
set(ASSET_OUTPUT_SOURCE "${CMAKE_CURRENT_BINARY_DIR}/assets.cpp")

set(ASSET_FILES
    "${CMAKE_CURRENT_SOURCE_DIR}/img/ice_background.jpeg"
    "${CMAKE_CURRENT_SOURCE_DIR}/img/penguin.png"
    "${CMAKE_CURRENT_SOURCE_DIR}/img/star.png"
)

# Define the command to run the generator
add_custom_command(
    OUTPUT ${ASSET_OUTPUT_HEADER} ${ASSET_OUTPUT_SOURCE}
    COMMAND $<TARGET_FILE:generator> ${ASSET_FILES}
    DEPENDS generator ${ASSET_FILES}
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
)

# Only here because of an issue in SDL3_gfx
if(TARGET SDL3::SDL3)
    set(SDL3_LIB SDL3::SDL3)
endif()

FetchContent_Declare(
    SDL3_gfx
    GIT_REPOSITORY https://github.com/sabdul-khabir/SDL3_gfx
    GIT_TAG v1.0.1
)
FetchContent_MakeAvailable(SDL3_gfx)

# Only here because of an issue in SDL3_gfx
if(TARGET SDL3_gfx_Static)
    target_link_libraries(SDL3_gfx_Static PRIVATE SDL3::SDL3)
endif()
if(TARGET SDL3_gfx_Shared)
    target_link_libraries(SDL3_gfx_Shared PRIVATE SDL3::SDL3)
endif()

set(SOURCES
    main.cpp
    framerate.cpp
    framework.cpp
    Menu.cpp
    Skate.cpp
    About.cpp
    Finish.cpp
    util.cpp
    ${ASSET_OUTPUT_SOURCE}
)

add_executable(framework ${SOURCES})

target_include_directories(framework PRIVATE ${sdl3_gfx_SOURCE_DIR})
target_include_directories(framework PRIVATE ${CMAKE_CURRENT_BINARY_DIR})

target_compile_options(framework PRIVATE -Wall -Wpedantic -g)

### Uncomment these two lines on Linux for address sanitizer.
### This helps you identify the sources of segmentation faults.
### May not work outside Linux.

#target_compile_options(framework PRIVATE -g -fsanitize=address)
#target_link_options(framework PRIVATE -fsanitize=address)

target_link_libraries(framework PRIVATE
    SDL3_image::SDL3_image
    SDL3_gfx_Static
    SDL3::SDL3
)
