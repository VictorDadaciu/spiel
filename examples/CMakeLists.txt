cmake_minimum_required(VERSION 3.21..4.4)

include(FetchContent)

FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
)

FetchContent_MakeAvailable(raylib)

set(example_dirs
    basic
)

set(example_sources)
foreach(example_dir ${example_dirs})
    file(GLOB sources ${example_dir}/*.cpp)
    list(APPEND example_sources ${sources})
endforeach()

foreach(source ${example_sources})
    get_filename_component(example ${source} NAME)
    string(REPLACE ".cpp" "" example ${example})
    message("   Configuring example: ${example}...")
    add_executable(${example} ${source})
    target_link_libraries(${example} spiel raylib)
    target_compile_options(${example}
    PRIVATE
        -std=c++26
        -freflection
    )
endforeach()
