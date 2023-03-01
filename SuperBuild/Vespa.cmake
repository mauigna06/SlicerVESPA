message(STATUS "Vespa superbuild")

FetchContent_Declare(
    Vespa
    GIT_REPOSITORY https://gitlab.kitware.com/vtk-cgal/vespa.git
    GIT_TAG master
)

foreach(dep ${vespa_cli_deps})
    FetchContent_Populate(${dep})
endforeach()

FetchContent_Populate(Vespa)

# EXCLUDE from all to prevent install tree to be installed
add_subdirectory(${CMAKE_CURRENT_BINARY_DIR}/vespa-src ${CMAKE_CURRENT_BINARY_DIR}/vespa-build EXCLUDE_FROM_ALL)