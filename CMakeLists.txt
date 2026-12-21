cmake_minimum_required(VERSION 3.21..4.4)

project(
    spiel
    VERSION 0.0.2
    DESCRIPTION "Static properties and labels"
    LANGUAGES C CXX
)

include(GNUInstallDirs)

if (PROJECT_IS_TOP_LEVEL)
    message("spiel is the top-level project")
    set(SPIEL_IS_TOP_LEVEL ON)
endif()

list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")

add_library(spiel INTERFACE
    spiel/debug.h
    spiel/iterator.h
    spiel/labels.h
    spiel/properties.h
    spiel/table.h
    spiel/table_group.h
    spiel/utils.h
)

set_property(TARGET spiel
    PROPERTY CXX_STANDARD 26
)

target_compile_options(spiel
    INTERFACE
        -std=c++26
        -freflection
)

target_include_directories(spiel
    INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

option(SPIEL_INSTALL "Install spiel" ${SPIEL_IS_TOP_LEVEL})
if (${SPIEL_INSTALL})
    message("Configuring spiel install...")
    configure_file(${CMAKE_CURRENT_SOURCE_DIR}/cmake/spielConfig.cmake
        ${CMAKE_CURRENT_BINARY_DIR}/spielConfig.cmake
        COPYONLY
    )
    install(TARGETS spiel
        EXPORT spielTargets
    )
    install(EXPORT spielTargets
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/spiel/cmake
        NAMESPACE spiel::
    )
    install(FILES "${CMAKE_CURRENT_BINARY_DIR}/spielConfig.cmake"
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/spiel/cmake
    )
    install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/spiel"
        DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    )
    export(TARGETS spiel
        NAMESPACE spiel::
        FILE spielTargets.cmake
    )
endif()

option(SPIEL_BUILD_TESTS "Build tests" ${SPIEL_IS_TOP_LEVEL})
if (${SPIEL_BUILD_TESTS})
    message("Configuring spiel tests...")
    add_subdirectory(tests EXCLUDE_FROM_ALL)
endif()

option(SPIEL_BUILD_EXAMPLES "Build examples" ${SPIEL_IS_TOP_LEVEL})
if (${SPIEL_BUILD_EXAMPLES})
    message("Configuring spiel examples...")
    add_subdirectory(examples EXCLUDE_FROM_ALL)
endif()
