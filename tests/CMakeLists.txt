cmake_minimum_required(VERSION 3.21..4.4)

include(FetchContent)

FetchContent_Declare(
    vtl
    GIT_REPOSITORY https://github.com/VictorDadaciu/vtl.git
    GIT_TAG main
)

FetchContent_MakeAvailable(vtl)

add_executable(spiel_tests
    test_runner.cpp
    unit/basic_table_tests.cpp
    unit/table_group_tests.cpp
    unit/query_table_tests.cpp
    unit/utils_tests.cpp
)

target_include_directories(
    spiel_tests
    PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}
)

target_link_libraries(spiel_tests
    spiel
    vtl
)

set_property(TARGET spiel_tests
    PROPERTY CXX_STANDARD 26
)
target_compile_options(spiel_tests
PRIVATE
    -Wall
    -fno-omit-frame-pointer
    -static-libasan
    -fdiagnostics-all-candidates
)

option(SPIEL_RUN_TESTS "Run tests after build" ${SPIEL_IS_TOP_LEVEL})
if (${SPIEL_RUN_TESTS})
    message("Will run tests after build")
    add_custom_target(
        spiel_run_tests ALL
        DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/__dummy_file
    )
    add_custom_command(
        OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/__dummy_file
        COMMENT "Running tests..."
        COMMAND ./../build/tests/spiel_tests
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    )
    add_dependencies(spiel_run_tests spiel_tests)
endif()
