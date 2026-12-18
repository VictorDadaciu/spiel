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
    get_filename_component(suite ${source} DIRECTORY)
    get_filename_component(suite ${suite} NAME)
    set(proj ${suite}_${example})
    message("Configuring example: ${proj}...")
    add_executable(${proj} ${source})
    target_link_libraries(${proj} spiel raylib)
    target_compile_options(${proj}
    PRIVATE
        -std=c++26
        -freflection
    )
endforeach()
